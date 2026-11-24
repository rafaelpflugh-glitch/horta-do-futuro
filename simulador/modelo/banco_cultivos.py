"""
============================================================
HORTA DO FUTURO
DIGITAL TWIN

BANCO DE CULTIVOS PADRÃO
============================================================
"""

from modelo.configuracao import ConfiguracaoCultivo


CULTURAS_PADRAO = {
    "ALFACE": ConfiguracaoCultivo(
        nome="ALFACE",
        nome_cultivo="Alface Experimental #01",
        fase="VEGETATIVO",
        ph_min=5.5,
        ph_max=6.5,
        ec_min=1.0,
        ec_max=1.8,
        temperatura_ar_min=18.0,
        temperatura_ar_max=26.0,
        temperatura_agua_min=18.0,
        temperatura_agua_max=26.0,
        umidade_ar_min=50.0,
        umidade_ar_max=80.0,
        fotoperiodo_horas=16.0,
        inicio_luz_hora=6,
        inicio_luz_minuto=0
    ),
    "MANJERICÃO": ConfiguracaoCultivo(
        nome="MANJERICÃO",
        nome_cultivo="Manjericão Experimental #01",
        fase="VEGETATIVO",
        ph_min=5.5,
        ph_max=6.5,
        ec_min=1.0,
        ec_max=1.6,
        temperatura_ar_min=20.0,
        temperatura_ar_max=30.0,
        temperatura_agua_min=18.0,
        temperatura_agua_max=26.0,
        umidade_ar_min=50.0,
        umidade_ar_max=80.0,
        fotoperiodo_horas=16.0,
        inicio_luz_hora=6,
        inicio_luz_minuto=0
    ),
    "RÚCULA": ConfiguracaoCultivo(
        nome="RÚCULA",
        nome_cultivo="Rúcula Experimental #01",
        fase="VEGETATIVO",
        ph_min=6.0,
        ph_max=6.8,
        ec_min=0.8,
        ec_max=1.4,
        temperatura_ar_min=16.0,
        temperatura_ar_max=24.0,
        temperatura_agua_min=18.0,
        temperatura_agua_max=24.0,
        umidade_ar_min=50.0,
        umidade_ar_max=75.0,
        fotoperiodo_horas=16.0,
        inicio_luz_hora=6,
        inicio_luz_minuto=0
    ),
    "MORANGO": ConfiguracaoCultivo(
        nome="MORANGO",
        nome_cultivo="Morango Experimental #01",
        fase="FLORACAO",
        ph_min=5.5,
        ph_max=6.2,
        ec_min=1.2,
        ec_max=2.0,
        temperatura_ar_min=16.0,
        temperatura_ar_max=25.0,
        temperatura_agua_min=18.0,
        temperatura_agua_max=23.0,
        umidade_ar_min=55.0,
        umidade_ar_max=75.0,
        fotoperiodo_horas=14.0,
        inicio_luz_hora=6,
        inicio_luz_minuto=0
    )
}


def listar_culturas():
    return list(CULTURAS_PADRAO.keys())


def obter_configuracao_cultura(nome):
    if not nome:
        raise ValueError("O nome da cultura não pode ser vazio.")
    
    nome = str(nome).strip().upper()
    if nome not in CULTURAS_PADRAO:
        raise ValueError(f"Cultura padrão '{nome}' não encontrada.")
    
    configuracao = CULTURAS_PADRAO[nome]
    return ConfiguracaoCultivo(**configuracao.snapshot())


# Alias de compatibilidade caso alguma parte chame 'obter_cultura'
def obter_cultura(nome):
    return obter_configuracao_cultura(nome)