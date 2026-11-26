"""
============================================================
HORTA DO FUTURO
DIGITAL TWIN - MOTOR BIOLÓGICO COM SUPORTE A ESP32
============================================================
"""
import json
import os
import urllib.request
from modelo.configuracao import ConfiguracaoCultivo
from modelo.relogio_virtual import RelogioVirtual
from modelo.banco_cultivos import obter_configuracao_cultura

class Horta:

    FASES_VALIDAS = (
        "MUDA",
        "VEGETATIVO",
        "FLORAÇÃO / FRUTIFICAÇÃO",
    )

    def __init__(self):
        self.config = obter_configuracao_cultura("ALFACE")
        self.cultivo = getattr(self.config, "nome", getattr(self.config, "nome_cultivo", "ALFACE"))

        # Reservatório
        self.capacidade_reservatorio_ml = 10000.0
        self.volume_solucao_ml = self.capacidade_reservatorio_ml
        self.nivel_agua = 100.0

        # Configuração do Fertilizante
        self.nome_fertilizante = "Flex Azul + Vermelho (A+B)"
        self.gramas_por_litro_recomendado = 0.84  
        self.taxa_ph_down = 0.5       
        self.taxa_ph_up = 0.5          

        # Automação Independente (Bomba Submersa com Oxigenação em Cascata)
        self.perfil_automacao_ativo = "Bomba Submersa (Cascata)"
        self.bomba_agua_liga_min = 15
        self.bomba_agua_desliga_min = 15
        self.temp_exaustor_on = 28.0      # Fan de Exaustão (Saída de ar quente)
        self.temp_insuflador_on = 25.0    # Fan de Insuflação (Entrada de ar fresco)

        # Sensores
        self.temperatura_ar = 24.5
        self.umidade_ar = 60.0
        self.temperatura_agua = 22.0
        self.ph = 6.0
        self.ec = 1.4

        # Nutrição & Saúde
        self.historico_dosagem = []
        self.saude = 100.0
        self.status = "SAUDÁVEL"
        self.alertas = []

        # Atuadores e Relés
        self.ventilacao_exaustor = False
        self.ventilacao_insuflador = False
        self.bomba = True
        self.bomba_ar = True
        self.iluminacao = False  # Controlado por Relé (127V)
        self.intensidade_iluminacao_pwm = 0
        self.dimmer_manual_nivel = 100.0
        self.modo_dimmer_manual = False

        # Modos de operação (0 = AUTO, 1 = ON, 2 = OFF) - Espelhados com o ESP32
        self.modo_luz = 0
        self.modo_exaustor = 0
        self.modo_bomba_agua = 0

        # Calibração de sensores (Espelhada com o ESP32)
        self.offset_ph = 0.0
        self.fator_ec = 1.0

        # Endpoint do ESP32 (Modo Físico via Wi-Fi / API REST)
        self.esp32_ip = "http://192.168.4.1/api/cmd"

        # Relógio
        self.relogio = RelogioVirtual(hora=13, minuto=0)

        self._atualizar_nivel_agua()
        self.diagnosticar(minutos_decorridos=0)
        self.atualizar_fotoperiodo()

    @property
    def hora_atual(self):
        return self.relogio.hora

    @property
    def minuto_atual(self):
        return self.relogio.minuto

    @property
    def velocidade_tempo(self):
        return self.relogio.velocidade

    def definir_hora(self, hora, minuto):
        self.relogio.definir_hora(hora, minuto)
        self.atualizar_fotoperiodo()

    def avancar_tempo(self, minutos):
        self.relogio.avancar(minutos)
        self.atualizar_fotoperiodo()
        if self.automacao_ativa_interna():
            self.executar_automacao()
        self.diagnosticar(minutos_decorridos=abs(minutos))

    def configurar_velocidade_tempo(self, velocidade):
        self.relogio.configurar_velocidade(velocidade)

    def tick_tempo(self):
        minutos_passados = self.relogio.velocidade
        self.relogio.tick()
        self.atualizar_fotoperiodo()
        self.executar_automacao()
        self.diagnosticar(minutos_decorridos=minutos_passados)

    def automacao_ativa_interna(self):
        return True

    def alterar_temperatura_ar(self, valor):
        self.temperatura_ar = float(valor)

    def alterar_umidade_ar(self, valor):
        self.umidade_ar = float(valor)

    def alterar_temperatura_agua(self, valor):
        self.temperatura_agua = float(valor)

    def alterar_ph(self, valor):
        self.ph = float(valor)

    def alterar_ec(self, valor):
        self.ec = float(valor)

    def alterar_dimmer(self, valor):
        self.dimmer_manual_nivel = float(valor)
        if self.modo_dimmer_manual and self.iluminacao:
            self.intensidade_iluminacao_pwm = int(self.dimmer_manual_nivel)

    def definir_volume_reservatorio(self, litros):
        litros = max(0.5, min(500.0, float(litros)))
        self.capacidade_reservatorio_ml = litros * 1000.0
        self.volume_solucao_ml = self.capacidade_reservatorio_ml * (self.nivel_agua / 100.0)
        if hasattr(self, "config"):
            self.config.volume_litros = litros

    def alterar_nivel_agua(self, valor):
        valor = float(valor)
        self.nivel_agua = max(0.0, min(100.0, valor))
        self.volume_solucao_ml = (self.capacidade_reservatorio_ml * self.nivel_agua / 100.0)
        if self.nivel_agua <= 10:
            self.desligar_bomba()

    def _atualizar_nivel_agua(self):
        if self.capacidade_reservatorio_ml <= 0:
            self.volume_solucao_ml = 0.0
            self.nivel_agua = 0.0
            return
        self.volume_solucao_ml = max(0.0, min(self.capacidade_reservatorio_ml, float(self.volume_solucao_ml)))
        self.nivel_agua = (self.volume_solucao_ml / self.capacidade_reservatorio_ml * 100.0)

    def nivel_agua_status(self):
        if self.nivel_agua <= 0:
            return "VAZIO"
        if self.nivel_agua <= 25:
            return "CRÍTICO"
        if self.nivel_agua <= 50:
            return "BAIXO"
        return "ADEQUADO"

    def aplicar_parametros_automacao(self, bomba_liga, bomba_desliga, exaustor_on, insuflador_on, nome_perfil="Personalizado"):
        """Aplica parâmetros personalizados de automação de forma independente da receita."""
        self.bomba_agua_liga_min = int(bomba_liga)
        self.bomba_agua_desliga_min = int(bomba_desliga)
        self.temp_exaustor_on = float(exaustor_on)
        self.temp_insuflador_on = float(insuflador_on)
        self.perfil_automacao_ativo = nome_perfil

    def calcular_receita_dosagem(self):
        litros_atuais = max(0.5, self.volume_solucao_ml / 1000.0)
        ec_alvo = (self.config.ec_min + self.config.ec_max) / 2.0
        ph_alvo = (self.config.ph_min + self.config.ph_max) / 2.0

        diferenca_ec = max(0.0, ec_alvo - self.ec)
        diferenca_ph = self.ph - ph_alvo

        gramas_totais = diferenca_ec * self.gramas_por_litro_recomendado * litros_atuais
        
        if diferenca_ph > 0.2:
            dose_ph_down_ml = round(diferenca_ph * self.taxa_ph_down * litros_atuais, 1)
            dose_ph_up_ml = 0.0
            acao_ph = "Aplicar pH Down"
            ml_ph = dose_ph_down_ml
        elif diferenca_ph < -0.2:
            dose_ph_up_ml = round(abs(diferenca_ph) * self.taxa_ph_up * litros_atuais, 1)
            dose_ph_down_ml = 0.0
            acao_ph = "Aplicar pH Up"
            ml_ph = dose_ph_up_ml
        else:
            dose_ph_down_ml = 0.0
            dose_ph_up_ml = 0.0
            acao_ph = "Estável (Ideal)"
            ml_ph = 0.0

        return {
            "nome_fertilizante": self.nome_fertilizante,
            "quantidade_total_g": round(gramas_totais, 1),
            "gramas_fertilizante": round(gramas_totais, 1),
            "ph_down_ml": dose_ph_down_ml,
            "ph_up_ml": dose_ph_up_ml,
            "acao_ph": acao_ph,
            "ml_ph": ml_ph,
            "volume_litros": round(litros_atuais, 1),
            "volume_agua_litros": round(litros_atuais, 1)
        }

    def aplicar_dosagem(self, produto, quantidade):
        produto = str(produto).strip().upper()
        quantidade = float(quantidade)
        if quantidade <= 0:
            return

        litros = max(0.5, self.volume_solucao_ml / 1000.0)
        if "FERTILIZANTE" in produto or "NUTRIENTE" in produto:
            self.ec = round(self.ec + (quantidade / (self.gramas_por_litro_recomendado * litros)), 2)
        elif produto == "PH_DOWN":
            self.ph = round(max(2.0, self.ph - (quantidade / (self.taxa_ph_down * litros))), 1)
        elif produto == "PH_UP":
            self.ph = round(min(12.0, self.ph + (quantidade / (self.taxa_ph_up * litros))), 1)

        evento = {
            "produto": produto,
            "quantidade": quantidade,
            "ec_resultante": self.ec,
            "ph_resultante": self.ph
        }
        self.historico_dosagem.append(evento)
        self.diagnosticar()

    def atualizar_fotoperiodo(self):
        inicio_minutos = self.config.inicio_luz_hora * 60 + self.config.inicio_luz_minuto
        duracao_luz_minutos = int(round(self.config.fotoperiodo_horas * 60))
        fim_minutos = (inicio_minutos + duracao_luz_minutos) % 1440
        agora_minutos = self.hora_atual * 60 + self.minuto_atual

        no_horario_luz = False
        if inicio_minutos < fim_minutos:
            no_horario_luz = inicio_minutos <= agora_minutos < fim_minutos
        else:
            no_horario_luz = agora_minutos >= inicio_minutos or agora_minutos < fim_minutos

        # Lâmpada acionada por Relé conforme modo_luz (0=AUTO, 1=ON, 2=OFF)
        if self.modo_luz == 1:
            self.iluminacao = True
        elif self.modo_luz == 2:
            self.iluminacao = False
        else:
            self.iluminacao = no_horario_luz
        self.intensidade_iluminacao_pwm = 100 if self.iluminacao else 0

    def esta_no_periodo_luz(self):
        inicio = self.config.inicio_luz_hora * 60 + self.config.inicio_luz_minuto
        duracao = int(round(self.config.fotoperiodo_horas * 60))
        agora = self.hora_atual * 60 + self.minuto_atual
        if duracao >= 1440:
            return True
        if duracao <= 0:
            return False
        fim = (inicio + duracao) % 1440
        if inicio < fim:
            return inicio <= agora < fim
        return agora >= inicio or agora < fim

    def aplicar_configuracao(self, configuracao, enviar_para_esp32=False):
        if not isinstance(configuracao, ConfiguracaoCultivo):
            raise TypeError("A configuração deve ser uma ConfiguracaoCultivo.")
        self.config = configuracao
        self.cultivo = getattr(configuracao, "nome", getattr(configuracao, "nome_cultivo", self.cultivo))
        self.diagnosticar(minutos_decorridos=0)
        self.atualizar_fotoperiodo()

        if enviar_para_esp32:
            self.sincronizar_com_esp32()

    def sincronizar_com_esp32(self):
        try:
            pacote = {
                "cmd": "set_config",
                "cultura": getattr(self.config, "nome", self.cultivo),
                "fase": self.config.fase,
                "ph_min": self.config.ph_min,
                "ph_max": self.config.ph_max,
                "ec_min": self.config.ec_min,
                "ec_max": self.config.ec_max,
                "temp_ar_min": self.config.temperatura_ar_min,
                "temp_ar_max": self.config.temperatura_ar_max,
                "temp_agua_min": self.config.temperatura_agua_min,
                "temp_agua_max": self.config.temperatura_agua_max,
                "umidade_min": self.config.umidade_ar_min,
                "umidade_max": self.config.umidade_ar_max,
                "fotoperiodo": self.config.fotoperiodo_horas,
                "inicio_luz": self.config.inicio_luz_hora,
                "inicio_minuto": self.config.inicio_luz_minuto,
                "bomba_on": getattr(self.config, "bomba_on_min", self.bomba_agua_liga_min),
                "bomba_off": getattr(self.config, "bomba_off_min", self.bomba_agua_desliga_min),
                "volume_litros": getattr(self.config, "volume_litros", self.capacidade_reservatorio_ml / 1000.0),
            }
            payload = json.dumps(pacote).encode("utf-8")
            req = urllib.request.Request(
                self.esp32_ip,
                data=payload,
                headers={"Content-Type": "application/json"}
            )
            with urllib.request.urlopen(req, timeout=2) as response:
                print("📡 Sincronizado com sucesso com o ESP32:", response.read().decode())
        except Exception as e:
            print("⚠️ Aviso: Não foi possível conectar ao ESP32 físico:", e)

    def selecionar_cultura(self, nome):
        configuracao = obter_configuracao_cultura(nome)
        self.aplicar_configuracao(configuracao)

    def ligar_ventilacao_exaustor(self):
        self.ventilacao_exaustor = True

    def desligar_ventilacao_exaustor(self):
        self.ventilacao_exaustor = False

    def ligar_ventilacao_insuflador(self):
        self.ventilacao_insuflador = True

    def desligar_ventilacao_insuflador(self):
        self.ventilacao_insuflador = False

    def ligar_bomba(self):
        if self.nivel_agua > 10:
            self.bomba = True
        else:
            self.bomba = False

    def desligar_bomba(self):
        self.bomba = False

    def diagnosticar(self, minutos_decorridos=0):
        # Fórmula unificada nas 3 interfaces (ESP32, Gêmeo Python e Web App):
        # Pesos: pH=25, EC=25, Nível=20, TempAr=10, TempAgua=10, Umidade=10 (Total = 100 pts)
        self.alertas = []
        pontos = 100.0

        if self.nivel_agua <= 0:
            pontos -= 20.0
            self.alertas.append("⚠️ Sem água no reservatório")
        elif self.nivel_agua <= 20:
            pontos -= 20.0
            self.alertas.append("⚠️ Nível de água baixo")

        if self.ph < self.config.ph_min:
            pontos -= 25.0
            self.alertas.append("⚠️ pH ácido (Necessita pH Up)")
        elif self.ph > self.config.ph_max:
            pontos -= 25.0
            self.alertas.append("⚠️ pH alcalino (Necessita pH Down)")

        if self.ec < self.config.ec_min:
            pontos -= 25.0
            self.alertas.append("⚠️ Falta nutrientes (Adicione Fertilizante)")
        elif self.ec > self.config.ec_max:
            pontos -= 25.0
            self.alertas.append("⚠️ Excesso de sais (Adicione água pura)")

        if self.temperatura_ar < self.config.temperatura_ar_min or self.temperatura_ar > self.config.temperatura_ar_max:
            pontos -= 10.0
            self.alertas.append("⚠️ Temp. do ar inadequada")

        if self.umidade_ar < self.config.umidade_ar_min or self.umidade_ar > self.config.umidade_ar_max:
            pontos -= 10.0
            self.alertas.append("⚠️ Umidade do ar inadequada")

        if self.temperatura_agua < self.config.temperatura_agua_min or self.temperatura_agua > self.config.temperatura_agua_max:
            pontos -= 10.0
            self.alertas.append("⚠️ Temp. da água inadequada")

        self.saude = max(0.0, pontos)

        if self.saude >= 90:
            self.status = "EXCELENTE"
        elif self.saude >= 70:
            self.status = "BOA"
        elif self.saude >= 50:
            self.status = "ATENÇÃO"
        else:
            self.status = "CRÍTICO"

        return round(self.saude, 1)

    def executar_automacao(self):
        # 1. Lógica do Exaustor com histerese (-2.0°C / -5.0%) — idêntica ao ESP32
        limite_temp = getattr(self.config, "temperatura_ar_max", self.temp_exaustor_on)
        limite_umid = getattr(self.config, "umidade_ar_max", 80.0)
        if self.modo_exaustor == 1:
            self.ligar_ventilacao_exaustor()
        elif self.modo_exaustor == 2:
            self.desligar_ventilacao_exaustor()
        else:
            if self.temperatura_ar > limite_temp or self.umidade_ar > limite_umid:
                self.ligar_ventilacao_exaustor()
            elif self.temperatura_ar <= (limite_temp - 2.0) and self.umidade_ar <= (limite_umid - 5.0):
                self.desligar_ventilacao_exaustor()

        # Espelha estado único de ventilação (hardware possui 1 canal de relé de exaustão no GPIO 27)
        self.ventilacao_insuflador = self.ventilacao_exaustor

        # 3. Lógica da Bomba Submersa (Circulação + Oxigenação em Cascata com proteção anti-seco)
        nivel_critico = self.nivel_agua <= 10.0

        if nivel_critico:
            self.desligar_bomba()
        elif self.modo_bomba_agua == 1:
            self.ligar_bomba()
        elif self.modo_bomba_agua == 2:
            self.desligar_bomba()
        else:
            bon = max(1, int(getattr(self.config, "bomba_on_min", self.bomba_agua_liga_min)))
            boff = max(0, int(getattr(self.config, "bomba_off_min", self.bomba_agua_desliga_min)))
            if boff <= 0:
                self.ligar_bomba()
            else:
                ciclo = max(1, bon + boff)
                minuto_ciclo = (self.hora_atual * 60 + self.minuto_atual) % ciclo
                if minuto_ciclo < bon:
                    self.ligar_bomba()
                else:
                    self.desligar_bomba()

        # Espelha oxigenação pela queda/cascata da própria bomba submersa
        self.bomba_ar = self.bomba

        self.atualizar_fotoperiodo()

    def resetar(self):
        self.temperatura_ar = 24.5
        self.umidade_ar = 60.0
        self.temperatura_agua = 22.0
        self.ph = 6.0
        self.ec = 1.4

        self.capacidade_reservatorio_ml = 10000.0
        self.volume_solucao_ml = self.capacidade_reservatorio_ml
        self.nivel_agua = 100.0

        self.perfil_automacao_ativo = "Bomba Submersa (Cascata)"
        self.bomba_agua_liga_min = 15
        self.bomba_agua_desliga_min = 15
        self.temp_exaustor_on = 28.0
        self.temp_insuflador_on = 25.0

        self.historico_dosagem = []
        self.saude = 100.0
        self.status = "SAUDÁVEL"
        self.alertas = []

        self.ventilacao_exaustor = False
        self.ventilacao_insuflador = False
        self.bomba = False
        self.iluminacao = False
        self.intensidade_iluminacao_pwm = 0
        self.dimmer_manual_nivel = 100.0
        self.modo_dimmer_manual = False

        self.relogio.definir_hora(13, 0)
        self.relogio.configurar_velocidade(1)

        self._atualizar_nivel_agua()
        self.diagnosticar(minutos_decorridos=0)
        self.atualizar_fotoperiodo()

    def snapshot(self):
        nome_cultivo = getattr(self.config, "nome_cultivo", getattr(self.config, "nome", self.cultivo))
        return {
            "cultivo": self.cultivo,
            "nome_cultivo": nome_cultivo,
            "fase": self.config.fase,
            "temperatura_ar": self.temperatura_ar,
            "umidade_ar": self.umidade_ar,
            "temperatura_agua": self.temperatura_agua,
            "ph": self.ph,
            "ec": self.ec,
            "capacidade_reservatorio_ml": self.capacidade_reservatorio_ml,
            "volume_solucao_ml": self.volume_solucao_ml,
            "nivel_agua": self.nivel_agua,
            "nivel_agua_status": self.nivel_agua_status(),
            "perfil_automacao_ativo": self.perfil_automacao_ativo,
            "bomba_agua_liga_min": self.bomba_agua_liga_min,
            "bomba_agua_desliga_min": self.bomba_agua_desliga_min,
            "temp_exaustor_on": self.temp_exaustor_on,
            "temp_insuflador_on": self.temp_insuflador_on,
            "dosagem_recomendada": self.calcular_receita_dosagem(),
            "historico_dosagem": list(self.historico_dosagem),
            "saude": round(self.saude, 1),
            "status": self.status,
            "alertas": self.alertas,
            "ventilacao_exaustor": self.ventilacao_exaustor,
            "ventilacao_insuflador": self.ventilacao_insuflador,
            "bomba": self.bomba,
            "bomba_ar": self.bomba_ar,
            "iluminacao": self.iluminacao,
            "modo_luz": self.modo_luz,
            "modo_exaustor": self.modo_exaustor,
            "modo_bomba_agua": self.modo_bomba_agua,
            "offset_ph": self.offset_ph,
            "fator_ec": self.fator_ec,
            "intensidade_iluminacao_pwm": self.intensidade_iluminacao_pwm,
            "fotoperiodo_horas": self.config.fotoperiodo_horas,
            "inicio_luz_hora": self.config.inicio_luz_hora,
            "inicio_luz_minuto": self.config.inicio_luz_minuto,
            "hora_atual": self.hora_atual,
            "minuto_atual": self.minuto_atual,
            "periodo_luz": self.esta_no_periodo_luz(),
            "velocidade_tempo": self.velocidade_tempo,
            "configuracao": self.config.snapshot(),
        }