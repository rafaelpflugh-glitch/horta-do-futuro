#ifndef WEB_UI_H
#define WEB_UI_H

#include <Arduino.h>

//=================================================
// ÍCONE SVG PWA (100% OFFLINE)
//=================================================
const char ICON_SVG[] PROGMEM = R"HORTA_SVG(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 192 192">
<rect width="192" height="192" rx="40" fill="#02040A"/>
<rect x="8" y="8" width="176" height="176" rx="34" fill="#050B14" stroke="#38BDF8" stroke-width="4"/>
<path d="M96 42C66 56 50 84 56 116c4 20 18 32 40 34 22-2 36-14 40-34 6-32-10-60-40-74z" fill="none" stroke="#10B981" stroke-width="8" stroke-linejoin="round"/>
<path d="M96 58v92M96 92l-22-14M96 112l24-16" fill="none" stroke="#38BDF8" stroke-width="7" stroke-linecap="round"/>
<circle cx="96" cy="42" r="6" fill="#F59E0B"/>
</svg>)HORTA_SVG";

//=================================================
// MANIFEST PWA (Instalação como App em Tela Cheia)
//=================================================
const char MANIFEST_JSON[] PROGMEM = R"HORTA_MAN({
  "name": "HORTA DO FUTURO — Digital Twin & Computador de Plantas",
  "short_name": "Horta Futuro",
  "description": "Gêmeo Digital & Computador de Plantas (ESP32 Wi-Fi)",
  "start_url": "/",
  "display": "standalone",
  "orientation": "any",
  "background_color": "#02040A",
  "theme_color": "#050B14",
  "icons": [
    {
      "src": "/icon.svg",
      "sizes": "any",
      "type": "image/svg+xml",
      "purpose": "any maskable"
    }
  ]
})HORTA_MAN";

//=================================================
// INTERFACE WEB / PWA FIEL AO JANELA_PRINCIPAL.PY
// Responsivo 100% Mobile (360px+) e Desktop
// Paleta: #02040A / #050B14 / #080E1A / #1E293B / #38BDF8 / #F59E0B / #10B981
//=================================================
const char INDEX_HTML[] PROGMEM = R"HORTA_HTML(<!DOCTYPE html>
<html lang="pt-BR">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#050B14">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="apple-mobile-web-app-title" content="Horta Futuro">
<link rel="manifest" href="/manifest.json">
<link rel="icon" type="image/svg+xml" href="/icon.svg">
<title>HORTA DO FUTURO — Digital Twin &amp; Computador de Plantas</title>
<style>
:root{
  --bg:#02040A;
  --panel:#050B14;
  --box:#080E1A;
  --nav-act:#0F172A;
  --border:#1E293B;
  --border-hi:#334155;
  --text:#F8FAFC;
  --text-2:#CBD5E1;
  --muted:#94A3B8;
  --sec:#64748B;
  --blue:#38BDF8;
  --blue-h:#0284C7;
  --amber:#F59E0B;
  --amber-h:#D97706;
  --green:#10B981;
  --red:#EF4444;
  --teal:#2DD4BF;
  --orange:#FB923C;
  --theme:#38BDF8;
}
*{box-sizing:border-box;margin:0;padding:0;-webkit-tap-highlight-color:transparent}
html,body{max-width:100%;overflow-x:hidden}
body{
  font-family:"Segoe UI",system-ui,-apple-system,Roboto,sans-serif;
  background:var(--bg);color:var(--text);min-height:100vh;
  display:flex;
}

/* ==================== SIDEBAR ESQUERDA (DESKTOP) ==================== */
.sidebar{
  width:290px;min-width:290px;background:var(--panel);
  border-right:1px solid var(--border);
  display:flex;flex-direction:column;justify-content:space-between;
  height:100vh;position:sticky;top:0;z-index:40;
}
.sb-top{padding:24px 20px 8px}
.sb-brand{font-size:18px;font-weight:700;color:var(--text);letter-spacing:.3px}
.sb-sub{font-size:10px;font-weight:700;color:var(--blue);margin-top:4px;letter-spacing:.4px}
.sb-nav{padding:12px 14px;display:flex;flex-direction:column;gap:6px}
.sb-btn{
  width:100%;height:42px;padding:0 14px;border-radius:8px;border:none;
  background:transparent;color:var(--muted);font-family:inherit;
  font-size:13px;font-weight:700;text-align:left;cursor:pointer;
  display:flex;align-items:center;gap:10px;transition:.15s;
}
.sb-btn:hover{background:var(--nav-act);color:var(--text)}
.sb-btn.active{background:var(--nav-act);color:var(--theme)}

/* Box Simulador na Sidebar */
.sim-box{
  margin:14px;padding:12px 14px;background:var(--box);
  border:1px solid var(--border);border-radius:12px;
}
.sim-title{font-size:12px;font-weight:700;color:var(--theme);text-align:center;margin-bottom:8px}
.clock-box{
  background:var(--bg);border:1px solid var(--border);border-radius:8px;
  padding:7px 10px;text-align:center;font-size:13px;font-weight:700;color:var(--theme);
  margin-bottom:8px;
}
.vel-row{display:flex;justify-content:space-between;font-size:12px;color:var(--muted);margin-bottom:4px}
.vel-row b{color:var(--theme)}
input[type=range].ctk-slider{
  -webkit-appearance:none;appearance:none;width:100%;height:10px;
  border-radius:999px;background:var(--border);outline:none;margin:6px 0;
}
input[type=range].ctk-slider::-webkit-slider-thumb{
  -webkit-appearance:none;appearance:none;width:18px;height:18px;
  border-radius:50%;background:var(--text);cursor:pointer;border:2px solid var(--theme);
}
input[type=range].ctk-slider:disabled{opacity:.45;cursor:not-allowed}
.time-btns{display:grid;grid-template-columns:1fr 1fr;gap:6px;margin:6px 0}
.ctk-btn{
  min-height:36px;padding:7px 12px;border-radius:6px;border:1px solid transparent;
  font-family:inherit;font-size:12px;font-weight:700;cursor:pointer;
  display:inline-flex;align-items:center;justify-content:center;gap:6px;
  transition:.15s;text-align:center;line-height:1.25;
}
.ctk-btn:active{transform:scale(.99)}
.btn-dark{background:var(--nav-act);color:var(--text);border-color:var(--border)}
.btn-dark:hover{background:var(--border)}
.btn-slate{background:var(--border);color:var(--text)}
.btn-slate:hover{background:var(--border-hi)}
.btn-blue{background:var(--blue);color:var(--bg)}
.btn-blue:hover{background:var(--blue-h);color:var(--text)}
.btn-amber{background:var(--amber);color:var(--bg)}
.btn-amber:hover{background:var(--amber-h)}
.btn-red{background:#DC2626;color:var(--text)}
.btn-green-dark{background:#064E3B;color:#A7F3D0;border:1px solid var(--green)}
.btn-green-dark:hover{background:#047857}
.btn-emerald{background:var(--green);color:#fff}

/* ==================== CONTAINER PRINCIPAL ==================== */
.main-container{flex:1;display:flex;flex-direction:column;min-width:0;max-width:100%}
.header{
  min-height:60px;background:var(--panel);
  border-bottom:1px solid var(--border);
  padding:10px 24px;display:flex;align-items:center;justify-content:space-between;gap:10px;
  position:sticky;top:0;z-index:30;
}
.status-esp{
  font-size:13px;font-weight:700;color:var(--theme);
  display:flex;align-items:center;gap:6px;min-width:0;
  white-space:nowrap;overflow:hidden;text-overflow:ellipsis;
}
.switch-wrap{display:flex;align-items:center;gap:8px;cursor:pointer;user-select:none;flex-shrink:0}
.switch-wrap span{font-size:13px;font-weight:700;color:var(--muted)}
.sw-track{
  width:44px;height:22px;border-radius:999px;background:var(--border);
  position:relative;transition:.2s;flex-shrink:0;
}
.sw-track.on{background:var(--blue)}
.sw-thumb{
  width:16px;height:16px;border-radius:50%;background:var(--text);
  position:absolute;top:3px;left:3px;transition:.2s;
}
.sw-track.on .sw-thumb{left:25px}

/* Barra compacta de Relógio/Simulador visível apenas no Mobile */
.mobile-sim-bar{
  display:none;background:var(--box);border-bottom:1px solid var(--border);
  padding:8px 12px;gap:8px;align-items:center;justify-content:space-between;flex-wrap:wrap;
}
.mob-clock{font-size:12px;font-weight:700;color:var(--theme)}
.mob-sim-actions{display:flex;gap:6px;flex-wrap:wrap}
.mob-sim-actions .ctk-btn{min-height:30px;padding:4px 9px;font-size:11px}

.content-area{padding:22px 24px;flex:1;min-width:0;max-width:100%}
.tela{display:none;min-width:0;max-width:100%}
.tela.active{display:block}
.page-title{font-size:22px;font-weight:700;color:var(--text);line-height:1.25}
.page-sub{font-size:13px;font-weight:700;color:var(--muted);margin-top:4px;margin-bottom:14px;line-height:1.35}

/* Cards padrão CustomTkinter (#050B14 com borda #1E293B e raio 14px) */
.ctk-card{
  background:var(--panel);border:1px solid var(--border);
  border-radius:14px;padding:16px 18px;min-width:0;max-width:100%;
}
.sec-label{font-size:12px;font-weight:700;color:var(--sec);text-transform:uppercase;letter-spacing:.4px}
.sec-label.blue{color:var(--blue)}
.sec-label.amber{color:var(--amber)}

/* Layouts em Grid idênticos ao janela_principal.py */
.dash-grid{display:grid;grid-template-columns:6fr 5fr;gap:18px;align-items:start}
.dash-left{display:flex;flex-direction:column;gap:14px;min-width:0}
.saude-card{border-width:2px}
.saude-row{display:flex;align-items:center;gap:16px;margin-top:8px;flex-wrap:wrap}
.saude-pct{font-size:46px;font-weight:700;color:var(--green);line-height:1;flex-shrink:0}
.saude-txt{font-size:13px;color:var(--green);line-height:1.45;flex:1;min-width:0;white-space:pre-line;word-break:break-word}

.mini-grid{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin-top:12px}
.mini-card{
  background:var(--bg);border:1px solid var(--border);border-radius:10px;
  padding:11px 12px;display:flex;flex-direction:column;justify-content:space-between;min-height:74px;min-width:0;
}
.mini-title{font-size:12px;color:var(--muted);white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.mini-val{font-size:19px;font-weight:700;text-align:right;margin-top:6px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}

.act-row{
  background:var(--bg);border:1px solid var(--border);border-radius:8px;
  padding:9px 12px;margin-top:8px;display:flex;align-items:center;justify-content:space-between;gap:8px;flex-wrap:wrap;
}
.act-label{font-size:12px;font-weight:700;color:var(--text-2)}
.seg-group{
  display:inline-grid;grid-template-columns:repeat(3,60px);
  background:var(--panel);border:1px solid var(--border);border-radius:7px;padding:2px;gap:2px;
}
.seg-btn{
  height:30px;border:none;border-radius:5px;background:transparent;
  color:var(--muted);font-family:inherit;font-size:11px;font-weight:700;cursor:pointer;
}
.seg-btn:hover{background:var(--border);color:var(--text)}
.seg-btn.active{background:var(--blue);color:var(--bg)}

/* Coluna Direita: Sliders Slim Design */
.slider-list{display:flex;flex-direction:column;gap:8px;margin-top:12px}
.slider-card{
  background:var(--bg);border:1px solid var(--border);border-radius:8px;padding:10px 12px;min-width:0;
}
.slider-top{display:flex;justify-content:space-between;align-items:center;gap:8px;font-size:12px;font-weight:700;color:var(--text-2)}
.slider-val{font-size:13px;font-weight:700;color:var(--theme);flex-shrink:0}
.slider-meta{font-size:10.5px;color:var(--sec);margin-top:2px}

/* Tela 2: Comparativo de Sincronia */
.comp-tabs{display:flex;gap:6px;flex-wrap:wrap}
.comp-tab{
  height:30px;padding:0 12px;border-radius:6px;border:none;
  background:var(--nav-act);color:var(--muted);font-size:12px;font-weight:700;cursor:pointer;
}
.comp-tab.active{background:var(--border);color:var(--amber)}
.comp-grid{display:grid;grid-template-columns:1fr 1fr;gap:14px;margin-top:14px}
.comp-row{
  background:var(--bg);border-radius:8px;min-height:38px;padding:8px 12px;
  display:flex;align-items:center;justify-content:space-between;gap:8px;
  margin-top:8px;font-size:12px;color:var(--text-2);
}
.comp-row b{font-size:13px;flex-shrink:0}

/* Tela 3 & 6: Duas Colunas e Formulários */
.two-col{display:grid;grid-template-columns:1fr 1fr;gap:18px;align-items:stretch}
.inner-box{background:var(--bg);border:1px solid var(--border);border-radius:10px;padding:12px 14px;margin-top:12px;min-width:0}
.form-row{display:flex;align-items:center;justify-content:space-between;gap:10px;padding:7px 0;min-width:0}
.form-row label{font-size:12.5px;font-weight:700;color:var(--text-2)}
.ctk-input,.ctk-select{
  height:38px;padding:0 10px;border-radius:6px;border:1px solid var(--border);
  background:var(--bg);color:var(--text);font-family:inherit;font-size:13px;font-weight:700;
  outline:none;max-width:100%;min-width:0;
}
.ctk-input:focus,.ctk-select:focus{border-color:var(--blue)}
.inp-sm{width:96px;text-align:center}
.inp-md{width:190px}
.range-pair{display:flex;align-items:center;gap:6px;flex-shrink:0}
.range-pair .ctk-input{width:68px;text-align:center}
.btn-grid-2{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin-top:12px}

/* Tela 4: Receitas & Cultivo (3 Colunas) */
.three-col{display:grid;grid-template-columns:repeat(3,1fr);gap:16px;align-items:stretch}
.field-block{margin-top:12px;min-width:0}
.field-head{display:flex;justify-content:space-between;align-items:center;gap:8px;margin-bottom:5px;font-size:12px;color:var(--text-2)}
.guia-box{
  background:var(--box);border:1px solid var(--green);border-radius:10px;
  padding:12px 14px;margin-top:16px;
}
.seg-fase{
  display:grid;grid-template-columns:repeat(3,1fr);
  background:var(--bg);border:1px solid var(--border);border-radius:8px;padding:3px;gap:3px;margin-top:4px;
}
.seg-fase button{
  height:34px;border:none;border-radius:6px;background:transparent;
  color:var(--muted);font-family:inherit;font-size:12px;font-weight:700;cursor:pointer;
}
.seg-fase button.active{background:var(--blue);color:var(--bg)}
.resumo-box{
  background:var(--bg);border:1px solid var(--border);border-radius:8px;
  padding:12px 14px;margin-top:12px;display:flex;flex-direction:column;gap:8px;font-size:12px;color:var(--text);
}
.resumo-pair{display:flex;justify-content:space-between;gap:6px 12px;flex-wrap:wrap}

/* Tela 5: Gráficos & Logs */
.charts-top{display:grid;grid-template-columns:1fr 1fr;gap:16px;margin-bottom:16px}
canvas.plot{width:100%;max-width:100%;height:210px;display:block;background:var(--panel);border-radius:8px;margin-top:8px}

/* Tela 6: Monitor Matrix */
.matrix-box{
  background:#000000;border:1px solid #003311;border-radius:8px;
  color:#00FF66;font-family:Consolas,monospace;font-size:12px;
  padding:12px;height:390px;overflow-y:auto;overflow-x:hidden;
  white-space:pre-wrap;word-break:break-word;overflow-wrap:anywhere;
  line-height:1.45;margin-top:12px;max-width:100%;
}

/* Modais CustomTkinter */
.modal-backdrop{
  position:fixed;inset:0;background:rgba(0,0,0,.76);z-index:100;
  display:none;align-items:center;justify-content:center;padding:12px;
}
.modal-backdrop.open{display:flex}
.modal-win{
  width:100%;max-width:430px;max-height:90vh;overflow-y:auto;
  background:var(--panel);border:1px solid var(--border);
  border-radius:14px;padding:18px;box-shadow:0 20px 60px rgba(0,0,0,.8);
}
.modal-body{background:var(--box);border:1px solid var(--border);border-radius:10px;padding:12px 14px;margin:12px 0}

/* Barra Inferior Mobile */
.mobile-nav{
  display:none;position:fixed;left:0;right:0;bottom:0;z-index:50;
  background:rgba(5,11,20,.98);backdrop-filter:blur(10px);
  border-top:1px solid var(--border);
  grid-template-columns:repeat(6,1fr);
  padding:5px 4px calc(5px + env(safe-area-inset-bottom));
}
.m-btn{
  border:none;background:transparent;color:var(--muted);padding:6px 2px;
  border-radius:8px;font-size:10px;font-weight:700;cursor:pointer;
  display:flex;flex-direction:column;align-items:center;justify-content:center;gap:2px;
  min-width:0;min-height:48px;
}
.m-btn span:first-child{font-size:16px;line-height:1}
.m-btn.active{background:var(--nav-act);color:var(--theme)}

/* ==================== RESPONSIVO TABLET & CELULAR ==================== */
@media(max-width:1024px){
  .sidebar{display:none}
  .mobile-nav{display:grid}
  .mobile-sim-bar{display:flex}
  body{padding-bottom:calc(70px + env(safe-area-inset-bottom))}
  .dash-grid,.two-col,.three-col,.charts-top,.comp-grid{grid-template-columns:1fr}
  .content-area{padding:14px}
  .header{padding:10px 14px}
}
@media(max-width:560px){
  .header{padding:8px 12px;min-height:52px}
  .status-esp{font-size:11.5px}
  .switch-wrap span{font-size:11.5px}
  .content-area{padding:12px 10px}
  .page-title{font-size:17px}
  .page-sub{font-size:12px;margin-bottom:12px}
  .ctk-card{padding:13px 12px;border-radius:12px}
  .saude-pct{font-size:38px}
  .saude-txt{font-size:12px}
  .mini-grid{gap:8px}
  .mini-card{padding:9px 10px;min-height:68px}
  .mini-title{font-size:11px}
  .mini-val{font-size:15.5px}
  .act-row{flex-direction:column;align-items:stretch;gap:6px}
  .seg-group{display:grid;grid-template-columns:repeat(3,1fr);width:100%}
  .form-row{flex-direction:column;align-items:stretch;gap:5px}
  .inp-sm,.inp-md{width:100%;text-align:left}
  .range-pair{width:100%}
  .range-pair .ctk-input{flex:1;width:100%}
  .ctk-input,.ctk-select{font-size:15px}
  .btn-grid-2{grid-template-columns:1fr}
  canvas.plot{height:185px}
  .matrix-box{height:260px;font-size:11px}
  .comp-tab{padding:0 10px;font-size:11px;height:28px}
  .m-btn{font-size:9px}
}
</style>
</head>
<body>

<!-- ==================== SIDEBAR ESQUERDA (DESKTOP) ==================== -->
<aside class="sidebar">
  <div>
    <div class="sb-top">
      <div class="sb-brand">HORTA DO FUTURO</div>
      <div class="sb-sub">DIGITAL TWIN &amp; COMPUTADOR DE PLANTAS</div>
    </div>
    <nav class="sb-nav">
      <button class="sb-btn active" data-tela="dashboard">📊 Painel &amp; Controles</button>
      <button class="sb-btn" data-tela="comparativo">⚖️ Comparativo de Sincronia</button>
      <button class="sb-btn" data-tela="calibracao">🎛️ Calibração de Sensores</button>
      <button class="sb-btn" data-tela="nutricao">🌱 Receitas &amp; Cultivo</button>
      <button class="sb-btn" data-tela="graficos">📈 Gráficos &amp; Logs</button>
      <button class="sb-btn" data-tela="config">⚙️ Configurações ESP32</button>
    </nav>
  </div>

  <div class="sim-box">
    <div class="sim-title">CONTROLE DO SIMULADOR</div>
    <div class="clock-box" id="lbl-relogio">--:--  --/--/----</div>
    <div class="vel-row"><span>Velocidade:</span><b id="lbl-vel">1x</b></div>
    <input id="sl-vel" class="ctk-slider" type="range" min="1" max="10" step="1" value="1">
    <div class="time-btns">
      <button class="ctk-btn btn-dark" onclick="avancarTempo(60)">+1h</button>
      <button class="ctk-btn btn-dark" onclick="avancarTempo(1440)">+1d</button>
    </div>
    <button id="btn-sim-toggle" class="ctk-btn btn-amber" style="width:100%;margin-top:6px" onclick="alternarDemonstracao()">▶ INICIAR SIMULADOR</button>
    <button class="ctk-btn btn-slate" style="width:100%;margin-top:6px" onclick="resetarPlanta()">↺  RESETAR CULTIVO</button>
  </div>
</aside>

<!-- ==================== CONTAINER PRINCIPAL ==================== -->
<div class="main-container">
  <header class="header">
    <div id="lbl-status-esp" class="status-esp">● ESP32 CONECTADO (Wi-Fi)</div>
    <div style="display:flex;align-items:center;gap:10px">
      <button id="btn-alertas-som" class="ctk-btn btn-slate" style="min-height:30px;padding:4px 10px;font-size:11px;color:var(--green)" onclick="alternarAlertasTelefone()">🔔 Alertas: ON</button>
      <div class="switch-wrap" onclick="alternarModoHardware()">
        <div id="sw-hw-top" class="sw-track on"><div class="sw-thumb"></div></div>
        <span>Modo ESP32</span>
      </div>
    </div>
  </header>

  <!-- Banner de Alerta Crítico no Telefone (Som + Vibração) -->
  <div id="banner-alerta-tel" style="display:none;background:#7F1D1D;border-bottom:2px solid #EF4444;color:#FEF2F2;padding:10px 16px;font-size:12px;font-weight:700;align-items:center;justify-content:space-between;gap:10px">
    <span id="lbl-banner-alerta">🚨 ALERTA CRÍTICO NA HORTA</span>
    <button class="ctk-btn" style="min-height:26px;padding:2px 10px;background:#991B1B;color:#fff;font-size:11px" onclick="fecharBannerAlerta()">OK</button>
  </div>

  <!-- Barra compacta de Relógio & Simulador para Celular -->
  <div class="mobile-sim-bar">
    <span id="lbl-relogio-mob" class="mob-clock">RTC --:--</span>
    <div class="mob-sim-actions">
      <button class="ctk-btn btn-dark" onclick="avancarTempo(60)">+1h</button>
      <button class="ctk-btn btn-dark" onclick="avancarTempo(1440)">+1d</button>
      <button id="btn-sim-mob" class="ctk-btn btn-amber" onclick="alternarDemonstracao()">▶ Sim</button>
      <button class="ctk-btn btn-slate" onclick="resetarPlanta()">↺</button>
    </div>
  </div>

  <main class="content-area">

    <!-- ==================== 1. PAINEL & CONTROLES ==================== -->
    <section id="tela-dashboard" class="tela active">
      <div class="page-title">Painel Geral • Gêmeo Digital &amp; Computador de Plantas</div>
      <div id="lbl-sub-cultivo" class="page-sub">ALFACE EXPERIMENTAL #01 • Fase: VEGETATIVO • Dia: 0 (Hardware ESP32)</div>

      <div class="dash-grid">
        <!-- Coluna Esquerda -->
        <div class="dash-left">
          <div id="card-saude" class="ctk-card saude-card" style="border-color:var(--green)">
            <div class="sec-label">ÍNDICE DE SAÚDE BIOLÓGICA</div>
            <div class="saude-row">
              <div id="lbl-saude-pct" class="saude-pct">100%</div>
              <div id="lbl-saude-txt" class="saude-txt">✅ Condições ideais para o desenvolvimento</div>
            </div>
          </div>

          <div class="ctk-card">
            <div class="sec-label">ATMOSFERA E CLIMA</div>
            <div class="mini-grid">
              <div class="mini-card"><div class="mini-title">🌡️ Temperatura</div><div id="d-temp" class="mini-val" style="color:var(--red)">24.5 °C</div></div>
              <div class="mini-card"><div class="mini-title">💦 Umidade</div><div id="d-umid" class="mini-val" style="color:var(--blue)">60 %</div></div>
              <div class="mini-card"><div class="mini-title">💨 Exaustores</div><div id="d-fan" class="mini-val" style="color:var(--muted)">OFF (Auto)</div></div>
              <div class="mini-card"><div class="mini-title">☀️ Iluminação</div><div id="d-luz" class="mini-val" style="color:var(--amber)">ON (Ativa)</div></div>
            </div>
          </div>

          <div class="ctk-card">
            <div class="sec-label">SOLUÇÃO HIDROPÔNICA &amp; RESERVATÓRIO</div>
            <div class="mini-grid">
              <div class="mini-card"><div class="mini-title">🌊 Temp. Água</div><div id="d-tagua" class="mini-val" style="color:var(--teal)">22.0 °C</div></div>
              <div class="mini-card"><div class="mini-title">🧪 pH Solução</div><div id="d-ph" class="mini-val" style="color:var(--blue)">6.00</div></div>
              <div class="mini-card"><div class="mini-title">⚡ EC Nutrientes</div><div id="d-ec" class="mini-val" style="color:var(--orange)">1.4 mS/cm</div></div>
              <div class="mini-card"><div class="mini-title">🪣 Nível Tanque</div><div id="d-nivel" class="mini-val" style="color:var(--green)">OK (100%)</div></div>
            </div>
          </div>

          <div class="ctk-card">
            <div class="sec-label blue" style="margin-bottom:6px">CONTROLE DE ATUADORES &amp; RELÉS (ESPELHADO ESP32 / TFT)</div>
            <div class="act-row">
              <span class="act-label">☀️ Painel LED Grow (Relé 3):</span>
              <div class="seg-group">
                <button id="seg-luz-0" class="seg-btn active" onclick="setModoAtuador('modo_luz',0)">AUTO</button>
                <button id="seg-luz-1" class="seg-btn" onclick="setModoAtuador('modo_luz',1)">ON</button>
                <button id="seg-luz-2" class="seg-btn" onclick="setModoAtuador('modo_luz',2)">OFF</button>
              </div>
            </div>
            <div class="act-row">
              <span class="act-label">💨 Exaustor Climático (Relé 4):</span>
              <div class="seg-group">
                <button id="seg-fan-0" class="seg-btn active" onclick="setModoAtuador('modo_exaustor',0)">AUTO</button>
                <button id="seg-fan-1" class="seg-btn" onclick="setModoAtuador('modo_exaustor',1)">ON</button>
                <button id="seg-fan-2" class="seg-btn" onclick="setModoAtuador('modo_exaustor',2)">OFF</button>
              </div>
            </div>
            <div class="act-row">
              <span class="act-label">💧 Bomba Submersa / Cascata (Relé 1):</span>
              <div class="seg-group">
                <button id="seg-bomba-0" class="seg-btn active" onclick="setModoAtuador('modo_bomba_agua',0)">AUTO</button>
                <button id="seg-bomba-1" class="seg-btn" onclick="setModoAtuador('modo_bomba_agua',1)">ON</button>
                <button id="seg-bomba-2" class="seg-btn" onclick="setModoAtuador('modo_bomba_agua',2)">OFF</button>
              </div>
            </div>
            <div class="act-row">
              <span class="act-label">🌊 Oxigenação em Cascata / Relé 2:</span>
              <b id="lbl-bomba-ar" style="font-size:12px;color:var(--green)">CASCATA: ON | RELÉ 2: RESERVA</b>
            </div>
          </div>
        </div>

        <!-- Coluna Direita: Simulador Manual -->
        <div class="ctk-card">
          <div class="sec-label">SIMULADOR DE SENSORES (MANUAL)</div>
          <div style="font-size:11px;color:var(--muted);margin-top:2px">Desative o Modo ESP32 acima para mover os seletores:</div>
          <div class="slider-list">
            <div class="slider-card">
              <div class="slider-top"><span>🌡️ Temperatura do ar</span><span id="sv-tar" class="slider-val">24.5 °C</span></div>
              <input id="sl-tar" class="ctk-slider sim-sl" type="range" min="10" max="40" step="0.1" value="24.5" disabled oninput="onSimSlider('temperatura_ar',this.value)">
              <div id="sm-tar" class="slider-meta">Meta: 18 a 26 °C</div>
            </div>
            <div class="slider-card">
              <div class="slider-top"><span>💦 Umidade do ar</span><span id="sv-umi" class="slider-val">60.0 %</span></div>
              <input id="sl-umi" class="ctk-slider sim-sl" type="range" min="0" max="100" step="1" value="60" disabled oninput="onSimSlider('umidade_ar',this.value)">
              <div id="sm-umi" class="slider-meta">Meta: 50 a 80 %</div>
            </div>
            <div class="slider-card">
              <div class="slider-top"><span>🌊 Temperatura da água</span><span id="sv-tag" class="slider-val">22.0 °C</span></div>
              <input id="sl-tag" class="ctk-slider sim-sl" type="range" min="5" max="40" step="0.1" value="22.0" disabled oninput="onSimSlider('temperatura_agua',this.value)">
              <div id="sm-tag" class="slider-meta">Meta: 18 a 26 °C</div>
            </div>
            <div class="slider-card">
              <div class="slider-top"><span>🧪 pH</span><span id="sv-ph" class="slider-val">6.00</span></div>
              <input id="sl-ph" class="ctk-slider sim-sl" type="range" min="2" max="12" step="0.05" value="6.0" disabled oninput="onSimSlider('ph',this.value)">
              <div id="sm-ph" class="slider-meta">Meta: 5.5 a 6.5</div>
            </div>
            <div class="slider-card">
              <div class="slider-top"><span>⚡ EC</span><span id="sv-ec" class="slider-val">1.40 mS/cm</span></div>
              <input id="sl-ec" class="ctk-slider sim-sl" type="range" min="0" max="3" step="0.05" value="1.4" disabled oninput="onSimSlider('ec',this.value)">
              <div id="sm-ec" class="slider-meta">Meta: 1.0 a 1.8 mS/cm</div>
            </div>
            <div class="slider-card">
              <div class="slider-top"><span>🪣 Nível da água</span><span id="sv-niv" class="slider-val">100.0 %</span></div>
              <input id="sl-niv" class="ctk-slider sim-sl" type="range" min="0" max="100" step="1" value="100" disabled oninput="onSimSlider('nivel_agua',this.value)">
              <div class="slider-meta">Meta: 100 % (Boia de Nível DWC)</div>
            </div>
          </div>
        </div>
      </div>
    </section>

    <!-- ==================== 2. COMPARATIVO DE SINCRONIA ==================== -->
    <section id="tela-comparativo" class="tela">
      <div class="page-title">Diagnóstico de Sincronia • ESP32 vs. Gêmeo Digital</div>
      <div class="page-sub">Validação da precisão preditiva do modelo frente às leituras físicas do hardware.</div>

      <div class="ctk-card">
        <div style="display:flex;justify-content:space-between;align-items:center;gap:10px;flex-wrap:wrap">
          <span class="sec-label">CURVAS TEMPORAIS DE SINCRONIA</span>
          <div class="comp-tabs">
            <button class="comp-tab active" data-sinc="ph">pH</button>
            <button class="comp-tab" data-sinc="ec">EC</button>
            <button class="comp-tab" data-sinc="temp_ar">Temp. Ar</button>
            <button class="comp-tab" data-sinc="temp_agua">Temp. Água</button>
            <button class="comp-tab" data-sinc="umidade">Umidade</button>
          </div>
        </div>
        <canvas id="cv-sinc" class="plot"></canvas>
      </div>

      <div class="comp-grid">
        <div class="ctk-card">
          <div class="sec-label blue" style="margin-bottom:8px">📡 HARDWARE REAL (ESP32)</div>
          <div class="comp-row"><span>Índice de Saúde Biológica</span><b id="cr-saude" style="color:var(--blue)">--</b></div>
          <div class="comp-row"><span>Temperatura do Ar</span><b id="cr-tar" style="color:var(--blue)">--</b></div>
          <div class="comp-row"><span>Umidade Relativa</span><b id="cr-umi" style="color:var(--blue)">--</b></div>
          <div class="comp-row"><span>Temperatura da Água</span><b id="cr-tag" style="color:var(--blue)">--</b></div>
          <div class="comp-row"><span>pH da Solução</span><b id="cr-ph" style="color:var(--blue)">--</b></div>
          <div class="comp-row"><span>Condutividade Elétrica (EC)</span><b id="cr-ec" style="color:var(--blue)">--</b></div>
          <div class="comp-row"><span>Nível do Reservatório</span><b id="cr-niv" style="color:var(--blue)">--</b></div>
        </div>
        <div class="ctk-card">
          <div class="sec-label amber" style="margin-bottom:8px">🔮 GÊMEO DIGITAL (PREDITIVO)</div>
          <div class="comp-row"><span>Índice de Saúde Biológica</span><b id="cg-saude" style="color:var(--amber)">--</b></div>
          <div class="comp-row"><span>Temperatura do Ar</span><b id="cg-tar" style="color:var(--amber)">--</b></div>
          <div class="comp-row"><span>Umidade Relativa</span><b id="cg-umi" style="color:var(--amber)">--</b></div>
          <div class="comp-row"><span>Temperatura da Água</span><b id="cg-tag" style="color:var(--amber)">--</b></div>
          <div class="comp-row"><span>pH da Solução</span><b id="cg-ph" style="color:var(--amber)">--</b></div>
          <div class="comp-row"><span>Condutividade Elétrica (EC)</span><b id="cg-ec" style="color:var(--amber)">--</b></div>
          <div class="comp-row"><span>Nível do Reservatório</span><b id="cg-niv" style="color:var(--amber)">--</b></div>
        </div>
      </div>
    </section>

    <!-- ==================== 3. CALIBRAÇÃO DE SENSORES ==================== -->
    <section id="tela-calibracao" class="tela">
      <div class="two-col">
        <div class="ctk-card">
          <div style="font-size:15px;font-weight:700;color:var(--blue)">🎛️ PAINEL DE CALIBRAÇÃO DE SENSORES</div>
          <div style="font-size:12px;color:var(--muted);margin-top:4px">Ajuste os fatores de correção para alinhar as leituras da bancada física.</div>
          <div class="inner-box">
            <div class="form-row">
              <label>Offset Sonda pH (+/-):</label>
              <input id="in-off-ph" class="ctk-input inp-sm" type="number" step="0.1" value="0.0">
            </div>
            <div class="form-row">
              <label>Fator Ganho Condutividade (EC):</label>
              <input id="in-fat-ec" class="ctk-input inp-sm" type="number" step="0.05" value="1.0">
            </div>
          </div>
          <button class="ctk-btn btn-blue" style="width:100%;height:42px;margin-top:16px;font-size:13px" onclick="aplicarCalibracao()">⚡ APLICAR &amp; ENVIAR AO ESP32</button>
        </div>

        <div class="ctk-card">
          <div class="sec-label" style="margin-bottom:12px">INSTRUÇÕES DE CALIBRAÇÃO</div>
          <div style="font-size:12.5px;color:var(--text-2);line-height:1.65;white-space:pre-line">1. pH Offset:
   Coloque a sonda no tampão pH 7.0. Se a leitura indicar 7.2, ajusta-se o Offset para -0.2.

2. Fator Ganho EC:
   Submerja a sonda na solução padrão 1.41 mS/cm. Se a leitura for 1.30, divida 1.41/1.30 e insira o multiplicador correspondente.

3. Envio ao Hardware:
   Certifique-se de que o 'Modo ESP32' está ativo no topo para transmitir via Wi-Fi diretamente ao ESP32.</div>
        </div>
      </div>
    </section>

    <!-- ==================== 4. RECEITAS & CULTIVO ==================== -->
    <section id="tela-nutricao" class="tela">
      <div class="three-col">
        <!-- Coluna 1 -->
        <div class="ctk-card">
          <div class="sec-label blue">1. RECEITA &amp; IDENTIDADE DO CULTIVO</div>
          <div style="font-size:11px;color:var(--sec);margin-top:2px">Defina o perfil salvo e a espécie da planta.</div>

          <div class="field-block">
            <div class="field-head">
              <span>Meus Cultivos Salvos</span>
              <div style="display:flex;gap:6px">
                <button class="ctk-btn btn-slate" style="min-height:28px;padding:3px 10px;color:var(--blue);font-size:11px" onclick="novoCultivoLimpo()">＋ Novo</button>
                <button class="ctk-btn btn-slate" style="min-height:28px;padding:3px 9px;color:var(--red);font-size:11px" onclick="excluirCultivoSalvo()">🗑️</button>
              </div>
            </div>
            <select id="sel-cultivo-salvo" class="ctk-select" style="width:100%" onchange="carregarCultivoSalvo(this.value)"></select>
          </div>

          <div class="field-block">
            <div class="field-head">
              <span>Tipo de Planta</span>
              <div style="display:flex;gap:6px">
                <button class="ctk-btn btn-slate" style="min-height:28px;padding:3px 10px;color:var(--amber);font-size:11px" onclick="abrirModal('modal-especie')">＋ Nova</button>
                <button class="ctk-btn btn-slate" style="min-height:28px;padding:3px 9px;color:var(--red);font-size:11px" onclick="excluirEspecieCustom()">🗑️</button>
              </div>
            </div>
            <select id="sel-especie" class="ctk-select" style="width:100%" onchange="selecionarEspecie(this.value)"></select>
          </div>

          <div class="field-block">
            <div class="field-head"><span>Nome do Cultivo Ativo</span></div>
            <input id="in-nome-cultivo" class="ctk-input" type="text" style="width:100%" value="Alface Experimental #01">
          </div>

          <div class="guia-box">
            <div style="font-size:12px;font-weight:700;color:var(--green);margin-bottom:6px">💡 GUIA DE CORREÇÃO NUTRICIONAL</div>
            <div id="lbl-guia-nutri" style="font-size:11.5px;color:var(--text-2);line-height:1.5;white-space:pre-line">Vol: 10.0L | Fert A+B: +0.0g
pH Correção: Estável (0.0ml)</div>
            <button class="ctk-btn btn-green-dark" style="width:100%;margin-top:10px;font-size:11px" onclick="aplicarCorrecaoSimulador()">🧪 APLICAR CORREÇÃO NO SIMULADOR</button>
          </div>
        </div>

        <!-- Coluna 2 -->
        <div class="ctk-card">
          <div class="sec-label blue">2. PERFIS DE AUTOMAÇÃO</div>
          <div style="font-size:11px;color:var(--sec);margin-top:2px">Ciclos de iluminação, rega e controle climático.</div>

          <div class="field-block">
            <div class="field-head"><span>Fase de Crescimento</span></div>
            <div class="seg-fase">
              <button id="bf-MUDA" onclick="mudarFase('MUDA')">MUDAS</button>
              <button id="bf-VEGETATIVO" class="active" onclick="mudarFase('VEGETATIVO')">VEGA</button>
              <button id="bf-FLORACAO" onclick="mudarFase('FLORACAO')">FLORA</button>
            </div>
          </div>

          <div class="resumo-box">
            <div id="res-luz">☀️ Iluminação: 16.0 h/dia (Início 06:00)</div>
            <div id="res-bomba">💧 Circulação / Cascata: 15m ON / 15m OFF</div>
            <div id="res-fan">💨 Clima: Exaustão &gt; 26.0°C</div>
          </div>

          <button class="ctk-btn btn-slate" style="width:100%;margin-top:14px;color:var(--blue)" onclick="abrirModal('modal-auto')">⚙️ CONFIGURAR PARÂMETROS</button>
          <button class="ctk-btn" style="width:100%;margin-top:6px;background:transparent;color:var(--amber)" onclick="novoCultivoLimpo()">↺ Restaurar Automação Padrão</button>
        </div>

        <!-- Coluna 3 -->
        <div class="ctk-card" style="display:flex;flex-direction:column;justify-content:space-between">
          <div>
            <div class="sec-label blue">3. METAS &amp; ASSISTENTE NUTRICIONAL</div>
            <div style="font-size:11px;color:var(--sec);margin-top:2px">Limites ideais de pH e fertilização.</div>

            <div class="resumo-box">
              <div class="resumo-pair"><span id="res-ph">🧪 pH: 5.5 a 6.5</span><span id="res-ec">⚡ EC: 1.0 a 1.8</span></div>
              <div class="resumo-pair"><span id="res-tar">🌡️ Ar: 18.0 a 26.0 °C</span><span id="res-tag">🌊 Água: 18.0 a 26.0 °C</span></div>
              <div id="res-umi">💦 Umidade Ar: 50.0 a 80.0 %</div>
            </div>

            <button class="ctk-btn btn-slate" style="width:100%;margin-top:12px;color:var(--green)" onclick="abrirModal('modal-metas')">⚙️ AJUSTAR LIMITES BIOLÓGICOS</button>

            <div style="margin-top:16px">
              <div class="sec-label" style="font-size:11px">FERTILIZANTE COMERCIAL</div>
              <div class="form-row" style="margin-top:4px">
                <label style="font-weight:400">Produto:</label>
                <input id="in-fert-nome" class="ctk-input inp-md" type="text" value="Flex Azul + Vermelho (A+B)">
              </div>
              <div class="form-row">
                <label style="font-weight:400">g/L por +1.0 EC:</label>
                <input id="in-fert-taxa" class="ctk-input inp-sm" type="number" step="0.01" value="0.84" onchange="atualizarInterface()">
              </div>
              <div class="form-row">
                <label style="font-weight:400">🪣 Volume Reservatório (L):</label>
                <input id="in-vol-litros" class="ctk-input inp-sm" type="number" step="0.5" min="0.5" max="500" value="10.0" onchange="alterarVolumeReservatorio(this.value)">
              </div>
            </div>
          </div>

          <div class="btn-grid-2">
            <button class="ctk-btn btn-dark" style="min-height:42px" onclick="salvarReceitaLocal()">💾 SALVAR</button>
            <button class="ctk-btn btn-blue" style="min-height:42px" onclick="sincronizarReceitaESP32()">⚡ SINCRONIZAR</button>
          </div>
        </div>
      </div>
    </section>

    <!-- ==================== 5. GRÁFICOS & LOGS ==================== -->
    <section id="tela-graficos" class="tela">
      <div class="charts-top">
        <div class="ctk-card">
          <div class="sec-label" style="text-align:center">EVOLUÇÃO DA SAÚDE BIOLÓGICA (%)</div>
          <canvas id="cv-saude" class="plot"></canvas>
        </div>
        <div class="ctk-card">
          <div class="sec-label" style="text-align:center">DINÂMICA DE NUTRIÇÃO (pH &amp; EC)</div>
          <canvas id="cv-nutri" class="plot"></canvas>
        </div>
      </div>
      <div class="ctk-card">
        <div style="display:flex;justify-content:space-between;align-items:center;gap:10px;flex-wrap:wrap">
          <span class="sec-label">MONITORAMENTO TÉRMICO (AR vs ÁGUA)</span>
          <div style="display:flex;gap:8px;flex-wrap:wrap">
            <button class="ctk-btn btn-dark" onclick="exportarLogsCSV()">📥 EXPORTAR LOGS (CSV)</button>
            <a id="btn-sd-link" class="ctk-btn btn-slate" href="/api/csv" target="_blank" style="text-decoration:none;display:none">💾 CSV CARTÃO SD</a>
          </div>
        </div>
        <canvas id="cv-termico" class="plot"></canvas>
      </div>
    </section>

    <!-- ==================== 6. CONFIGURAÇÕES ESP32 ==================== -->
    <section id="tela-config" class="tela">
      <div class="two-col">
        <div class="ctk-card">
          <div class="sec-label">GERENCIAMENTO DE HARDWARE</div>
          <div class="switch-wrap" style="margin:14px 0" onclick="alternarModoHardware()">
            <div id="sw-hw-cfg" class="sw-track on"><div class="sw-thumb"></div></div>
            <span style="color:var(--text)">Ativar Comunicação com ESP32 (Wi-Fi)</span>
          </div>

          <div class="inner-box">
            <div style="font-size:12px;font-weight:700;color:var(--text-2);margin-bottom:6px">Status da Rede &amp; Periféricos ESP32:</div>
            <div id="cfg-info-rede" style="font-size:12px;color:var(--blue);line-height:1.6;word-break:break-word">Conectando ao ESP32...</div>
          </div>

          <div class="btn-grid-2">
            <button class="ctk-btn btn-dark" onclick="sincronizarRelogioRTC()">🕒 Sincronizar Relógio RTC</button>
            <button class="ctk-btn btn-dark" style="color:var(--blue)" onclick="solicitarTelemetriaAgora()">📡 Solicitar Telemetria Agora</button>
          </div>

          <div class="inner-box" style="margin-top:14px">
            <div style="font-size:12px;font-weight:700;color:var(--text-2);margin-bottom:8px">Configurar Wi-Fi Doméstico (Memória NVS):</div>
            <div class="form-row">
              <label>Rede Wi-Fi (SSID):</label>
              <input id="in-wifi-ssid" class="ctk-input inp-md" type="text" placeholder="Ex: MinhaCasa_2.4G">
            </div>
            <div class="form-row">
              <label>Senha Wi-Fi:</label>
              <input id="in-wifi-pass" class="ctk-input inp-md" type="password" placeholder="••••••••">
            </div>
            <div class="btn-grid-2">
              <button class="ctk-btn btn-blue" onclick="salvarWifiNVS()">💾 Salvar Wi-Fi &amp; Reiniciar</button>
              <button class="ctk-btn btn-slate" onclick="reiniciarESP32()">🔄 Reiniciar ESP32</button>
            </div>
          </div>
        </div>

        <div class="ctk-card">
          <div class="sec-label">DIAGNÓSTICO DE HARDWARE &amp; SENSORES</div>
          <div class="inner-box" style="margin-top:12px">
            <div class="form-row"><label>ESP32 / Comunicação:</label><span id="diag-esp" style="font-weight:700;color:var(--green)">Online (Wi-Fi)</span></div>
            <div class="form-row"><label>Sensor Clima (DHT22):</label><span id="diag-dht" style="font-weight:700;color:var(--green)">Online (GPIO 4)</span></div>
            <div class="form-row"><label>Sensor Água (DS18B20):</label><span id="diag-ds18" style="font-weight:700;color:var(--green)">Online (GPIO 13)</span></div>
            <div class="form-row"><label>Relógio Real (DS3231):</label><span id="diag-rtc" style="font-weight:700;color:var(--blue)">Verificando...</span></div>
            <div class="form-row"><label>Cartão MicroSD (Logs):</label><span id="diag-sd" style="font-weight:700;color:var(--muted)">Verificando...</span></div>
            <div class="form-row"><label>Memória NVS (Receita):</label><span id="diag-nvs" style="font-weight:700;color:var(--green)">Persistência Ativa</span></div>
          </div>
          <div class="inner-box" style="margin-top:12px">
            <div style="font-size:11px;font-weight:700;color:var(--muted);margin-bottom:6px">ESTADO DOS 4 RELÉS (LOW-TRIGGER)</div>
            <div id="diag-reles" style="font-size:12px;color:var(--text);line-height:1.6">Luz: -- | Exaustor: -- | Bomba Submersa: -- | Relé 2: Reserva</div>
          </div>
          <div class="inner-box" style="margin-top:12px">
            <div style="font-size:11px;font-weight:700;color:var(--muted);margin-bottom:4px">ÚLTIMO EVENTO DO SISTEMA</div>
            <div id="diag-evento" style="font-size:12px;color:var(--text-2);line-height:1.5">Sistema inicializado. Interface sincronizada.</div>
          </div>
        </div>
      </div>
    </section>

  </main>
</div>

<!-- ==================== NAVEGAÇÃO MOBILE ==================== -->
<nav class="mobile-nav">
  <button class="m-btn active" data-tela="dashboard"><span>📊</span><span>Painel</span></button>
  <button class="m-btn" data-tela="comparativo"><span>⚖️</span><span>Sincronia</span></button>
  <button class="m-btn" data-tela="calibracao"><span>🎛️</span><span>Calibrar</span></button>
  <button class="m-btn" data-tela="nutricao"><span>🌱</span><span>Cultivo</span></button>
  <button class="m-btn" data-tela="graficos"><span>📈</span><span>Gráficos</span></button>
  <button class="m-btn" data-tela="config"><span>⚙️</span><span>ESP32</span></button>
</nav>

<!-- ==================== MODAL 1: AUTOMAÇÃO ==================== -->
<div id="modal-auto" class="modal-backdrop">
  <div class="modal-win">
    <div style="font-size:15px;font-weight:700;color:var(--blue);text-align:center">⚙️ PARÂMETROS DE AUTOMAÇÃO</div>
    <div class="modal-body">
      <div class="form-row"><label>Horas de Luz / Dia (h):</label><input id="m-foto" class="ctk-input inp-sm" type="number" step="0.5"></div>
      <div class="form-row"><label>Início da Luz (Hora 0-23):</label><input id="m-hora" class="ctk-input inp-sm" type="number"></div>
      <div class="form-row"><label>Início da Luz (Minuto 0-59):</label><input id="m-min" class="ctk-input inp-sm" type="number"></div>
      <div style="height:1px;background:var(--border);margin:6px 0"></div>
      <div class="form-row"><label>Bomba Submersa - ON (min):</label><input id="m-bon" class="ctk-input inp-sm" type="number"></div>
      <div class="form-row"><label>Bomba Submersa - PAUSA (min, 0=24h):</label><input id="m-boff" class="ctk-input inp-sm" type="number"></div>
    </div>
    <div class="btn-grid-2">
      <button class="ctk-btn btn-dark" onclick="fecharModais()">CANCELAR</button>
      <button class="ctk-btn btn-blue" onclick="salvarModalAutomacao()">SALVAR PARÂMETROS</button>
    </div>
  </div>
</div>

<!-- ==================== MODAL 2: LIMITES BIOLÓGICOS ==================== -->
<div id="modal-metas" class="modal-backdrop">
  <div class="modal-win">
    <div style="font-size:15px;font-weight:700;color:var(--green);text-align:center">⚙️ LIMITES BIOLÓGICOS</div>
    <div class="modal-body">
      <div class="form-row"><label>pH:</label><div class="range-pair"><input id="m-ph-min" class="ctk-input" type="number" step="0.1"><span style="color:var(--muted);font-size:11px">até</span><input id="m-ph-max" class="ctk-input" type="number" step="0.1"></div></div>
      <div class="form-row"><label>EC (mS/cm):</label><div class="range-pair"><input id="m-ec-min" class="ctk-input" type="number" step="0.1"><span style="color:var(--muted);font-size:11px">até</span><input id="m-ec-max" class="ctk-input" type="number" step="0.1"></div></div>
      <div class="form-row"><label>Temp. Ar (°C):</label><div class="range-pair"><input id="m-tar-min" class="ctk-input" type="number" step="0.5"><span style="color:var(--muted);font-size:11px">até</span><input id="m-tar-max" class="ctk-input" type="number" step="0.5"></div></div>
      <div class="form-row"><label>Temp. Água (°C):</label><div class="range-pair"><input id="m-tag-min" class="ctk-input" type="number" step="0.5"><span style="color:var(--muted);font-size:11px">até</span><input id="m-tag-max" class="ctk-input" type="number" step="0.5"></div></div>
      <div class="form-row"><label>Umidade (%):</label><div class="range-pair"><input id="m-umi-min" class="ctk-input" type="number" step="1"><span style="color:var(--muted);font-size:11px">até</span><input id="m-umi-max" class="ctk-input" type="number" step="1"></div></div>
    </div>
    <div class="btn-grid-2">
      <button class="ctk-btn btn-dark" onclick="fecharModais()">CANCELAR</button>
      <button class="ctk-btn btn-emerald" onclick="salvarModalMetas()">SALVAR LIMITES</button>
    </div>
  </div>
</div>

<!-- ==================== MODAL 3: NOVA ESPÉCIE (CONDIÇÕES IDEAIS COMPLETAS) ==================== -->
<div id="modal-especie" class="modal-backdrop">
  <div class="modal-win" style="max-height:92vh;overflow-y:auto">
    <div style="font-size:15px;font-weight:700;color:var(--amber);text-align:center">🌾 CADASTRAR NOVA ESPÉCIE</div>
    <div class="modal-body">
      <div class="field-block" style="margin-top:0">
        <div class="field-head"><span>Nome da Espécie (ex: TOMATE, COENTRO):</span></div>
        <input id="m-esp-nome" class="ctk-input" type="text" style="width:100%">
      </div>
      <div class="form-row"><label>pH Ideal (Mín / Máx):</label><div class="range-pair"><input id="m-esp-ph-min" class="ctk-input" type="number" step="0.1" value="5.8"><span style="color:var(--muted);font-size:11px">até</span><input id="m-esp-ph-max" class="ctk-input" type="number" step="0.1" value="6.5"></div></div>
      <div class="form-row"><label>EC Ideal (mS/cm):</label><div class="range-pair"><input id="m-esp-ec-min" class="ctk-input" type="number" step="0.1" value="1.2"><span style="color:var(--muted);font-size:11px">até</span><input id="m-esp-ec-max" class="ctk-input" type="number" step="0.1" value="2.0"></div></div>
      <div class="form-row"><label>Temp. Ar (°C):</label><div class="range-pair"><input id="m-esp-tar-min" class="ctk-input" type="number" step="0.5" value="18"><span style="color:var(--muted);font-size:11px">até</span><input id="m-esp-tar-max" class="ctk-input" type="number" step="0.5" value="28"></div></div>
      <div class="form-row"><label>Temp. Água (°C):</label><div class="range-pair"><input id="m-esp-tag-min" class="ctk-input" type="number" step="0.5" value="18"><span style="color:var(--muted);font-size:11px">até</span><input id="m-esp-tag-max" class="ctk-input" type="number" step="0.5" value="24"></div></div>
      <div class="form-row"><label>Umidade Ar (%):</label><div class="range-pair"><input id="m-esp-umi-min" class="ctk-input" type="number" step="1" value="55"><span style="color:var(--muted);font-size:11px">até</span><input id="m-esp-umi-max" class="ctk-input" type="number" step="1" value="80"></div></div>
      <div class="form-row"><label>Fotoperíodo (h) / Vol (L):</label><div class="range-pair"><input id="m-esp-foto" class="ctk-input" type="number" step="1" value="16"><span style="color:var(--muted);font-size:11px">/</span><input id="m-esp-vol" class="ctk-input" type="number" step="0.5" value="10"></div></div>
    </div>
    <div class="btn-grid-2">
      <button class="ctk-btn btn-dark" onclick="fecharModais()">CANCELAR</button>
      <button class="ctk-btn btn-amber" onclick="salvarNovaEspecie()">CADASTRAR ESPÉCIE</button>
    </div>
  </div>
</div>

<script>
const $ = id => document.getElementById(id);

const ESPECIES_PADRAO_KEYS = ["ALFACE"];
const ESPECIES_BASE = {
  "ALFACE": { ph_min:5.5, ph_max:6.5, ec_min:1.0, ec_max:1.8, temp_ar_min:18, temp_ar_max:26, temp_agua_min:18, temp_agua_max:26, umidade_min:50, umidade_max:80, fotoperiodo:16, volume_litros:10.0 }
};

let cultivosSalvos = {
  "Alface Experimental #01": { cultura:"ALFACE", fase:"VEGETATIVO", ...ESPECIES_BASE["ALFACE"], inicio_luz:6, inicio_minuto:0, bomba_on:15, bomba_off:15, fertilizante:"Flex Azul + Vermelho (A+B)", taxa_ab:0.84 }
};

try{
  const espLS = JSON.parse(localStorage.getItem('horta_especies_custom') || '{}');
  Object.assign(ESPECIES_BASE, espLS);
  const culLS = JSON.parse(localStorage.getItem('horta_cultivos_salvos') || 'null');
  if(culLS && Object.keys(culLS).length) cultivosSalvos = culLS;
}catch(e){}

function persistirStorageLocal(){
  try{
    const custom = {};
    Object.keys(ESPECIES_BASE).forEach(k => { if(!ESPECIES_PADRAO_KEYS.includes(k)) custom[k] = ESPECIES_BASE[k]; });
    localStorage.setItem('horta_especies_custom', JSON.stringify(custom));
    localStorage.setItem('horta_cultivos_salvos', JSON.stringify(cultivosSalvos));
  }catch(e){}
}

let alertasTelefoneAtivos = true;
let ultimoAlertaChave = '';
let ultimoAlertaTs = 0;

function alternarAlertasTelefone(){
  alertasTelefoneAtivos = !alertasTelefoneAtivos;
  const b = $('btn-alertas-som');
  b.textContent = alertasTelefoneAtivos ? '🔔 Alertas: ON' : '🔕 Mudo';
  b.style.color = alertasTelefoneAtivos ? 'var(--green)' : 'var(--muted)';
  if(!alertasTelefoneAtivos) fecharBannerAlerta();
}

function fecharBannerAlerta(){
  $('banner-alerta-tel').style.display = 'none';
}

function tocarBipAlerta(){
  try{
    const Ctx = window.AudioContext || window.webkitAudioContext;
    if(!Ctx) return;
    const ctx = new Ctx();
    const osc = ctx.createOscillator();
    const g = ctx.createGain();
    osc.type = 'sine'; osc.frequency.value = 880;
    g.gain.setValueAtTime(0.15, ctx.currentTime);
    g.gain.exponentialRampToValueAtTime(0.001, ctx.currentTime + 0.35);
    osc.connect(g); g.connect(ctx.destination);
    osc.start(); osc.stop(ctx.currentTime + 0.36);
  }catch(e){}
}

function dispararAlertaTelefone(probs, saude){
  if(!alertasTelefoneAtivos || (probs.length === 0 && saude >= 70)){
    if(probs.length === 0) fecharBannerAlerta();
    return;
  }
  const chave = probs.join('|');
  const agora = Date.now();
  const texto = `🚨 ALERTA HORTA (Saúde ${saude}%): ` + probs.slice(0,2).join(' ');
  $('lbl-banner-alerta').textContent = texto;
  $('banner-alerta-tel').style.display = 'flex';
  if(chave !== ultimoAlertaChave || (agora - ultimoAlertaTs) > 30000){
    ultimoAlertaChave = chave;
    ultimoAlertaTs = agora;
    if(navigator.vibrate) navigator.vibrate([250, 100, 250]);
    tocarBipAlerta();
  }
}

function alterarVolumeReservatorio(val){
  const v = Math.max(0.5, Math.min(500, parseFloat(val) || 10.0));
  gem.volume_litros = v;
  receitaEditando = true;
  $('in-vol-litros').value = v.toFixed(1);
  atualizarInterface();
}

let modoHardwareReal = true;
let demonstracaoAtiva = false;
let paramSincAtivo = 'ph';
let minutosSimulados = 0;
let receitaEditando = false;

const gem = {
  nome_cultivo: "Alface Experimental #01",
  cultura: "ALFACE", fase: "VEGETATIVO",
  ph_min:5.5, ph_max:6.5, ec_min:1.0, ec_max:1.8,
  temp_ar_min:18, temp_ar_max:26, temp_agua_min:18, temp_agua_max:26,
  umidade_min:50, umidade_max:80,
  fotoperiodo:16, inicio_luz:6, inicio_minuto:0,
  bomba_on:15, bomba_off:15, volume_litros:10.0,
  temperatura_ar:24.5, umidade_ar:60.0, temperatura_agua:22.0,
  ph:6.0, ec:1.4, nivel_agua:100.0,
  saude:100.0, dia_cultivo:0,
  luz:true, exaustor:false, bomba_agua:true, bomba_ar:true,
  modo_luz:0, modo_exaustor:0, modo_bomba_agua:0,
  offset_ph:0.0, fator_ec:1.0,
  hora_v:13, min_v:0
};

let ultimoEsp = { ...gem, ip:"192.168.4.1", wifi_ap:false, rtc_ok:true, sd_ok:false, dht_ok:true, ds18_ok:true, uptime_s:0 };
let receitaSincronizadaInicial = false;

const hist = {
  saude:[100],
  ph:{ gem:[6.0], real:[6.0] },
  ec:{ gem:[1.4], real:[1.4] },
  temp_ar:{ gem:[24.5], real:[24.5] },
  temp_agua:{ gem:[22.0], real:[22.0] },
  umidade:{ gem:[60.0], real:[60.0] }
};
const logsCSV = [];

function addMatrixLog(msg){
  if(!msg || msg.startsWith('[ESP32]')) return;
  const el = $('diag-evento');
  if(el) el.textContent = msg;
}

function trocarTela(nome){
  document.querySelectorAll('.tela').forEach(el => el.classList.remove('active'));
  $('tela-' + nome).classList.add('active');
  document.querySelectorAll('[data-tela]').forEach(b => b.classList.toggle('active', b.dataset.tela === nome));
  window.scrollTo({ top:0, behavior:'instant' });
  setTimeout(desenharTodosGraficos, 50);
}
document.querySelectorAll('[data-tela]').forEach(b => b.addEventListener('click', () => trocarTela(b.dataset.tela)));

document.querySelectorAll('[data-sinc]').forEach(b => b.addEventListener('click', () => {
  paramSincAtivo = b.dataset.sinc;
  document.querySelectorAll('[data-sinc]').forEach(x => x.classList.toggle('active', x === b));
  desenharTodosGraficos();
}));

$('sl-vel').addEventListener('input', e => { $('lbl-vel').textContent = e.target.value + 'x'; });

function aplicarTemaModo(){
  const cor = modoHardwareReal ? '#38BDF8' : '#F59E0B';
  document.documentElement.style.setProperty('--theme', cor);
  $('sw-hw-top').classList.toggle('on', modoHardwareReal);
  $('sw-hw-cfg').classList.toggle('on', modoHardwareReal);
  document.querySelectorAll('.sim-sl').forEach(s => s.disabled = modoHardwareReal);
  if(modoHardwareReal){
    if(demonstracaoAtiva) alternarDemonstracao();
    $('lbl-status-esp').textContent = '● ESP32 CONECTADO (Wi-Fi)';
  } else {
    $('lbl-status-esp').textContent = '● SIMULADOR MANUAL';
  }
}

function alternarModoHardware(){
  modoHardwareReal = !modoHardwareReal;
  aplicarTemaModo();
  addMatrixLog(modoHardwareReal ? '[INFO] Modo ESP32 Wi-Fi ativado.' : '[INFO] Modo Simulador Manual ativado.');
  atualizarInterface();
}

function diagnosticarSimulador(minDecorridos){
  // Fórmula unificada nas 3 interfaces (ESP32, Gêmeo Python e Web App):
  // Pesos: pH=25, EC=25, Nível=20, TempAr=10, TempAgua=10, Umidade=10 (Total=100 pts)
  let pts = 100;
  if(gem.ph < gem.ph_min || gem.ph > gem.ph_max) pts -= 25;
  if(gem.ec < gem.ec_min || gem.ec > gem.ec_max) pts -= 25;
  if(gem.nivel_agua <= 20) pts -= 20;
  if(gem.temperatura_ar < gem.temp_ar_min || gem.temperatura_ar > gem.temp_ar_max) pts -= 10;
  if(gem.temperatura_agua < gem.temp_agua_min || gem.temperatura_agua > gem.temp_agua_max) pts -= 10;
  if(gem.umidade_ar < gem.umidade_min || gem.umidade_ar > gem.umidade_max) pts -= 10;
  gem.saude = Math.max(0, pts);

  const ini = gem.inicio_luz * 60 + gem.inicio_minuto;
  const dur = Math.round(gem.fotoperiodo * 60);
  const fim = (ini + dur) % 1440;
  const ag = gem.hora_v * 60 + gem.min_v;
  const noHorario = dur >= 1440 ? true : (dur <= 0 ? false : (ini < fim ? (ag >= ini && ag < fim) : (ag >= ini || ag < fim)));
  gem.luz = gem.modo_luz === 1 ? true : (gem.modo_luz === 2 ? false : noHorario);

  if(gem.modo_exaustor === 1) gem.exaustor = true;
  else if(gem.modo_exaustor === 2) gem.exaustor = false;
  else {
    if(gem.temperatura_ar > gem.temp_ar_max || gem.umidade_ar > gem.umidade_max) gem.exaustor = true;
    else if(gem.temperatura_ar <= (gem.temp_ar_max - 2.0) && gem.umidade_ar <= (gem.umidade_max - 5.0)) gem.exaustor = false;
  }

  const crit = gem.nivel_agua <= 10;
  if(crit) gem.bomba_agua = false;
  else if(gem.modo_bomba_agua === 1) gem.bomba_agua = true;
  else if(gem.modo_bomba_agua === 2) gem.bomba_agua = false;
  else if(gem.bomba_off <= 0) gem.bomba_agua = true;
  else {
    const ciclo = Math.max(1, gem.bomba_on + gem.bomba_off);
    gem.bomba_agua = (ag % ciclo) < gem.bomba_on;
  }
  gem.bomba_ar = gem.bomba_agua;
}

function onSimSlider(campo, val){
  if(modoHardwareReal) return;
  gem[campo] = parseFloat(val);
  sincronizarSliders(gem);
  diagnosticarSimulador(0);
  atualizarInterface();
}

function avancarTempo(min){
  if(modoHardwareReal){
    addMatrixLog('[AVISO] Desative o Modo ESP32 para avançar o tempo no Simulador.');
    return;
  }
  minutosSimulados += min;
  gem.dia_cultivo = Math.floor(minutosSimulados / 1440);
  const tot = gem.hora_v * 60 + gem.min_v + min;
  gem.hora_v = Math.floor((tot / 60) % 24);
  gem.min_v = tot % 60;
  diagnosticarSimulador(min);
  registrarHistorico();
  atualizarInterface();
}

function alternarDemonstracao(){
  if(modoHardwareReal && !demonstracaoAtiva){
    addMatrixLog('[AVISO] Alterne para o Modo Simulador para iniciar a simulação.');
    return;
  }
  demonstracaoAtiva = !demonstracaoAtiva;
  const b = $('btn-sim-toggle');
  const bm = $('btn-sim-mob');
  if(demonstracaoAtiva){
    b.textContent = '⏸ PAUSAR SIMULADOR'; b.className = 'ctk-btn btn-red';
    bm.textContent = '⏸ Pausar'; bm.className = 'ctk-btn btn-red';
  } else {
    b.textContent = '▶ INICIAR SIMULADOR'; b.className = 'ctk-btn btn-amber';
    bm.textContent = '▶ Sim'; bm.className = 'ctk-btn btn-amber';
  }
}

function resetarPlanta(){
  minutosSimulados = 0;
  Object.assign(gem, {
    temperatura_ar:24.5, umidade_ar:60.0, temperatura_agua:22.0,
    ph:6.0, ec:1.4, nivel_agua:100.0, saude:100.0, dia_cultivo:0, hora_v:13, min_v:0
  });
  hist.saude = [100];
  ['ph','ec','temp_ar','temp_agua','umidade'].forEach(k => {
    hist[k].gem = [gem[k === 'umidade' ? 'umidade_ar' : (k === 'temp_ar' ? 'temperatura_ar' : (k === 'temp_agua' ? 'temperatura_agua' : k))]];
    hist[k].real = [...hist[k].gem];
  });
  sincronizarSliders(gem);
  atualizarInterface();
  addMatrixLog('[SISTEMA] Cultivo resetado para o Dia 0.');
}

function sincronizarSliders(d){
  $('sl-tar').value = d.temperatura_ar; $('sv-tar').textContent = d.temperatura_ar.toFixed(1) + ' °C';
  $('sl-umi').value = d.umidade_ar;     $('sv-umi').textContent = d.umidade_ar.toFixed(1) + ' %';
  $('sl-tag').value = d.temperatura_agua; $('sv-tag').textContent = d.temperatura_agua.toFixed(1) + ' °C';
  $('sl-ph').value = d.ph;              $('sv-ph').textContent = d.ph.toFixed(2);
  $('sl-ec').value = d.ec;              $('sv-ec').textContent = d.ec.toFixed(2) + ' mS/cm';
  $('sl-niv').value = d.nivel_agua;     $('sv-niv').textContent = d.nivel_agua.toFixed(1) + ' %';
}

function atualizarResumosReceita(cfg){
  const pad = n => String(n).padStart(2,'0');
  $('res-luz').textContent = `☀️ Iluminação: ${Number(cfg.fotoperiodo).toFixed(1)} h/dia (Início ${pad(cfg.inicio_luz)}:${pad(cfg.inicio_minuto||0)})`;
  $('res-bomba').textContent = `💧 Cascata/Bomba: ${cfg.bomba_on}m ON / ${cfg.bomba_off}m OFF`;
  $('res-fan').textContent = `💨 Clima: Exaustão > ${Number(cfg.temp_ar_max).toFixed(1)}°C / ${Number(cfg.umidade_max).toFixed(0)}% (Hist. -2°C / -5%)`;
  $('res-ph').textContent = `🧪 pH: ${cfg.ph_min} a ${cfg.ph_max}`;
  $('res-ec').textContent = `⚡ EC: ${cfg.ec_min} a ${cfg.ec_max}`;
  $('res-tar').textContent = `🌡️ Ar: ${cfg.temp_ar_min} a ${cfg.temp_ar_max} °C`;
  $('res-tag').textContent = `🌊 Água: ${cfg.temp_agua_min} a ${cfg.temp_agua_max} °C`;
  $('res-umi').textContent = `💦 Umidade Ar: ${cfg.umidade_min} a ${cfg.umidade_max} %`;

  ['MUDA','VEGETATIVO','FLORACAO'].forEach(f => {
    const el = $('bf-' + f);
    if(el) el.classList.toggle('active', (cfg.fase || 'VEGETATIVO').indexOf(f.slice(0,4)) === 0);
  });

  const d = modoHardwareReal ? ultimoEsp : gem;
  const capLitros = Math.max(0.5, parseFloat($('in-vol-litros').value) || gem.volume_litros || 10.0);
  const litros = Math.max(0.5, (d.nivel_agua / 100) * capLitros);
  const taxa = parseFloat($('in-fert-taxa').value) || 0.84;
  const ecAlvo = (cfg.ec_min + cfg.ec_max) / 2;
  const phAlvo = (cfg.ph_min + cfg.ph_max) / 2;
  const diffEc = Math.max(0, ecAlvo - d.ec);
  const diffPh = d.ph - phAlvo;
  const gramas = diffEc * taxa * litros;
  let acaoPh = 'Estável (Ideal)', mlPh = 0;
  if(diffPh > 0.2){ acaoPh = 'Aplicar pH Down'; mlPh = diffPh * 0.5 * litros; }
  else if(diffPh < -0.2){ acaoPh = 'Aplicar pH Up'; mlPh = Math.abs(diffPh) * 0.5 * litros; }
  $('lbl-guia-nutri').textContent = `Vol: ${litros.toFixed(1)}L | Fert A+B: +${gramas.toFixed(1)}g\npH Correção: ${acaoPh} (${mlPh.toFixed(1)}ml)`;
}

function atualizarInterface(){
  const d = modoHardwareReal ? ultimoEsp : gem;
  const cfg = gem;

  const cultNome = ($('in-nome-cultivo').value || d.cultura || 'ALFACE').toUpperCase();
  const origem = modoHardwareReal ? 'Hardware ESP32' : 'Simulador';
  $('lbl-sub-cultivo').textContent = `${cultNome} • Fase: ${d.fase || cfg.fase} • Dia: ${d.dia_cultivo || 0} (${origem})`;

  const saude = Math.round(d.saude ?? 100);
  const statusSaude = saude >= 90 ? 'EXCELENTE' : (saude >= 70 ? 'BOA' : (saude >= 50 ? 'ATENÇÃO' : 'CRÍTICO'));
  const corSaude = saude >= 70 ? 'var(--green)' : (saude >= 50 ? 'var(--amber)' : 'var(--red)');
  $('lbl-saude-pct').textContent = saude + '%';
  $('lbl-saude-pct').style.color = corSaude;
  $('card-saude').style.borderColor = corSaude;

  const probs = [];
  if(modoHardwareReal && d.dht_ok === false) probs.push('• Sensor DHT22 offline (GPIO 4)');
  if(modoHardwareReal && d.ds18_ok === false) probs.push('• Sensor DS18B20 offline (GPIO 13)');
  if(d.ph < cfg.ph_min) probs.push(`• pH baixo (${d.ph.toFixed(2)} < ${cfg.ph_min})`);
  else if(d.ph > cfg.ph_max) probs.push(`• pH alto (${d.ph.toFixed(2)} > ${cfg.ph_max})`);
  if(d.ec < cfg.ec_min) probs.push(`• EC baixa (${d.ec.toFixed(1)} < ${cfg.ec_min})`);
  else if(d.ec > cfg.ec_max) probs.push(`• EC alta (${d.ec.toFixed(1)} > ${cfg.ec_max})`);
  if(d.temperatura_ar < cfg.temp_ar_min) probs.push(`• Ar frio (${d.temperatura_ar.toFixed(1)}°C)`);
  else if(d.temperatura_ar > cfg.temp_ar_max) probs.push(`• Ar quente (${d.temperatura_ar.toFixed(1)}°C)`);
  if(d.umidade_ar < cfg.umidade_min) probs.push(`• Umidade baixa (${d.umidade_ar.toFixed(0)}%)`);
  else if(d.umidade_ar > cfg.umidade_max) probs.push(`• Umidade alta (${d.umidade_ar.toFixed(0)}%)`);
  if(d.temperatura_agua < cfg.temp_agua_min) probs.push(`• Água fria (${d.temperatura_agua.toFixed(1)}°C)`);
  else if(d.temperatura_agua > cfg.temp_agua_max) probs.push(`• Água quente (${d.temperatura_agua.toFixed(1)}°C)`);
  if(d.nivel_agua <= 20) probs.push('• Reservatório baixo / Seco');

  if(probs.length === 0 && saude >= 70){
    $('lbl-saude-txt').textContent = `✅ ${statusSaude}: Condições ideais para o desenvolvimento`;
    $('lbl-saude-txt').style.color = 'var(--green)';
  } else {
    $('lbl-saude-txt').textContent = `⚠️ ${statusSaude} — Anomalias:\n` + probs.join('\n');
    $('lbl-saude-txt').style.color = corSaude;
  }
  dispararAlertaTelefone(probs, saude);

  $('d-temp').textContent = d.temperatura_ar.toFixed(1) + ' °C';
  $('d-umid').textContent = d.umidade_ar.toFixed(0) + ' %';
  $('d-tagua').textContent = d.temperatura_agua.toFixed(1) + ' °C';
  $('d-ph').textContent = d.ph.toFixed(2);
  $('d-ec').textContent = d.ec.toFixed(1) + ' mS/cm';
  $('d-nivel').textContent = d.nivel_agua > 90 ? 'OK (100%)' : d.nivel_agua.toFixed(0) + '%';
  $('d-nivel').style.color = d.nivel_agua > 20 ? 'var(--green)' : 'var(--red)';

  let fanTxt = 'OFF (Auto)', fanCol = 'var(--muted)';
  if(d.modo_exaustor === 1){ fanTxt = 'ON (Manual)'; fanCol = 'var(--green)'; }
  else if(d.modo_exaustor === 2){ fanTxt = 'OFF (Manual)'; fanCol = 'var(--red)'; }
  else if(d.exaustor){
    if(d.temperatura_ar > cfg.temp_ar_max){ fanTxt = 'ON (Calor)'; fanCol = 'var(--orange)'; }
    else { fanTxt = 'ON (Umidade)'; fanCol = 'var(--blue)'; }
  }
  $('d-fan').textContent = fanTxt; $('d-fan').style.color = fanCol;

  let luzTxt = d.luz ? 'ON (Ativa)' : 'OFF (Noturno)', luzCol = d.luz ? 'var(--amber)' : 'var(--muted)';
  if(d.modo_luz === 1){ luzTxt = 'ON (Manual)'; luzCol = 'var(--green)'; }
  else if(d.modo_luz === 2){ luzTxt = 'OFF (Manual)'; luzCol = 'var(--red)'; }
  $('d-luz').textContent = luzTxt; $('d-luz').style.color = luzCol;

  const setSeg = (p, m) => { for(let i=0;i<3;i++) $(p+'-'+i).classList.toggle('active', m===i); };
  setSeg('seg-luz', d.modo_luz);
  setSeg('seg-fan', d.modo_exaustor);
  setSeg('seg-bomba', d.modo_bomba_agua);

  const nivelCritico = d.nivel_agua <= 10;
  $('lbl-bomba-ar').textContent = nivelCritico ? 'CORTE ANTI-SECO (NÍVEL BAIXO)' : (d.bomba_agua ? 'CASCATA ATIVA (ON) | RELÉ 2: RESERVA' : 'EM PAUSA (CICLO) | RELÉ 2: RESERVA');
  $('lbl-bomba-ar').style.color = nivelCritico ? 'var(--red)' : (d.bomba_agua ? 'var(--green)' : 'var(--amber)');

  $('sm-tar').textContent = `Meta: ${cfg.temp_ar_min} a ${cfg.temp_ar_max} °C`;
  $('sm-umi').textContent = `Meta: ${cfg.umidade_min} a ${cfg.umidade_max} %`;
  $('sm-tag').textContent = `Meta: ${cfg.temp_agua_min} a ${cfg.temp_agua_max} °C`;
  $('sm-ph').textContent  = `Meta: ${cfg.ph_min} a ${cfg.ph_max}`;
  $('sm-ec').textContent  = `Meta: ${cfg.ec_min} a ${cfg.ec_max} mS/cm`;

  const r = ultimoEsp;
  $('cr-saude').textContent = Math.round(r.saude ?? saude) + '%';
  $('cr-tar').textContent = r.temperatura_ar.toFixed(1) + ' °C';
  $('cr-umi').textContent = r.umidade_ar.toFixed(0) + ' %';
  $('cr-tag').textContent = r.temperatura_agua.toFixed(1) + ' °C';
  $('cr-ph').textContent = r.ph.toFixed(2);
  $('cr-ec').textContent = r.ec.toFixed(1) + ' mS/cm';
  $('cr-niv').textContent = r.nivel_agua.toFixed(0) + '%';

  $('cg-saude').textContent = Math.round(gem.saude) + '%';
  $('cg-tar').textContent = gem.temperatura_ar.toFixed(1) + ' °C';
  $('cg-umi').textContent = gem.umidade_ar.toFixed(0) + ' %';
  $('cg-tag').textContent = gem.temperatura_agua.toFixed(1) + ' °C';
  $('cg-ph').textContent = gem.ph.toFixed(2);
  $('cg-ec').textContent = gem.ec.toFixed(1) + ' mS/cm';
  $('cg-niv').textContent = gem.nivel_agua.toFixed(0) + '%';

  const pad = n => String(n).padStart(2,'0');
  const dataStr = ultimoEsp.data || new Date().toLocaleDateString('pt-BR');
  let txtClk = `${pad(gem.hora_v)}:${pad(gem.min_v)}  Dia ${gem.dia_cultivo}`;
  if(modoHardwareReal && ultimoEsp.hora) txtClk = `RTC ${ultimoEsp.hora}  ${dataStr}`;
  $('lbl-relogio').textContent = txtClk;
  $('lbl-relogio-mob').textContent = txtClk;

  $('cfg-info-rede').innerHTML =
    `• Modo Wi-Fi: <b>${ultimoEsp.wifi_ap ? 'Access Point Reserva (HortaDoFuturo)' : 'Rede Local (horta.local)'}</b><br>` +
    `• Endereço IP: <b>http://${ultimoEsp.ip || '192.168.4.1'}</b><br>` +
    `• RTC: <b>${ultimoEsp.rtc_ok ? 'DS3231 OK' : 'Soft Timer'}</b> | SD: <b>${ultimoEsp.sd_ok ? 'Gravando' : 'Não inserido'}</b>`;
  $('btn-sd-link').style.display = ultimoEsp.sd_ok ? 'inline-flex' : 'none';

  const setDiag = (id, txt, cor) => { const el = $(id); if(el){ el.textContent = txt; el.style.color = cor; } };
  setDiag('diag-esp', modoHardwareReal ? `Online (${ultimoEsp.ip || 'Wi-Fi'})` : 'Simulador Local', modoHardwareReal ? 'var(--green)' : 'var(--amber)');
  setDiag('diag-dht', ultimoEsp.dht_ok === false ? 'OFFLINE (Verificar GPIO 4)' : 'Online (GPIO 4)', ultimoEsp.dht_ok === false ? 'var(--red)' : 'var(--green)');
  setDiag('diag-ds18', ultimoEsp.ds18_ok === false ? 'OFFLINE (Verificar GPIO 13)' : 'Online (GPIO 13)', ultimoEsp.ds18_ok === false ? 'var(--red)' : 'var(--green)');
  setDiag('diag-rtc', ultimoEsp.rtc_ok ? 'DS3231 OK (I2C)' : 'Relógio Software (Fallback)', ultimoEsp.rtc_ok ? 'var(--green)' : 'var(--amber)');
  setDiag('diag-sd', ultimoEsp.sd_ok ? 'Gravando CSV (SPI)' : 'Não inserido', ultimoEsp.sd_ok ? 'var(--green)' : 'var(--muted)');
  const relEl = $('diag-reles');
  if(relEl) relEl.textContent = `Luz: ${d.luz ? 'ON' : 'OFF'} | Exaustor: ${d.exaustor ? 'ON' : 'OFF'} | Bomba Submersa: ${d.bomba_agua ? 'ON' : 'OFF'} | Relé 2: Reserva`;

  atualizarResumosReceita(cfg);
  desenharTodosGraficos();
}

function registrarHistorico(){
  const push = (arr, v) => { arr.push(v); if(arr.length > 30) arr.shift(); };
  push(hist.saude, modoHardwareReal ? (ultimoEsp.saude ?? 100) : gem.saude);
  push(hist.ph.gem, gem.ph);               push(hist.ph.real, ultimoEsp.ph);
  push(hist.ec.gem, gem.ec);               push(hist.ec.real, ultimoEsp.ec);
  push(hist.temp_ar.gem, gem.temperatura_ar); push(hist.temp_ar.real, ultimoEsp.temperatura_ar);
  push(hist.temp_agua.gem, gem.temperatura_agua); push(hist.temp_agua.real, ultimoEsp.temperatura_agua);
  push(hist.umidade.gem, gem.umidade_ar);  push(hist.umidade.real, ultimoEsp.umidade_ar);

  const d = modoHardwareReal ? ultimoEsp : gem;
  logsCSV.push([new Date().toISOString(), Math.round(d.saude), d.temperatura_ar.toFixed(1), d.umidade_ar.toFixed(0), d.temperatura_agua.toFixed(1), d.ph.toFixed(2), d.ec.toFixed(2)]);
  if(logsCSV.length > 1000) logsCSV.shift();
}

function drawPlot(id, series, yMin, yMax, opts = {}){
  const c = $(id);
  if(!c || !c.offsetWidth) return;
  const dpr = window.devicePixelRatio || 1;
  const w = c.offsetWidth, h = c.offsetHeight;
  c.width = w * dpr; c.height = h * dpr;
  const ctx = c.getContext('2d');
  ctx.scale(dpr, dpr);
  ctx.fillStyle = '#050B14';
  ctx.fillRect(0, 0, w, h);

  const hasRight = !!opts.rightAxis;
  const pL = 42, pR = hasRight ? 42 : 14, pT = 30, pB = 24;
  const gw = Math.max(40, w - pL - pR), gh = Math.max(40, h - pT - pB);
  const yOf = (v, mn, mx) => pT + gh - ((Math.max(mn, Math.min(mx, v)) - mn) / Math.max(0.0001, mx - mn)) * gh;

  // Faixa verde translúcida da Meta Ideal (se configurada)
  if(opts.band && opts.band.min !== undefined && opts.band.max !== undefined){
    const byTop = yOf(opts.band.max, yMin, yMax);
    const byBot = yOf(opts.band.min, yMin, yMax);
    ctx.fillStyle = opts.band.fill || 'rgba(16,185,129,0.13)';
    ctx.fillRect(pL, byTop, gw, Math.max(1, byBot - byTop));
    ctx.save();
    ctx.strokeStyle = 'rgba(16,185,129,0.55)';
    ctx.lineWidth = 1;
    ctx.setLineDash([4, 3]);
    ctx.beginPath();
    ctx.moveTo(pL, byTop); ctx.lineTo(pL + gw, byTop);
    ctx.moveTo(pL, byBot); ctx.lineTo(pL + gw, byBot);
    ctx.stroke();
    ctx.restore();
  }
  if(opts.warnBand){
    const wyTop = yOf(opts.warnBand.max, yMin, yMax);
    const wyBot = yOf(opts.warnBand.min, yMin, yMax);
    ctx.fillStyle = 'rgba(245,158,11,0.09)';
    ctx.fillRect(pL, wyTop, gw, Math.max(1, wyBot - wyTop));
  }

  // Grade horizontal e vertical
  ctx.strokeStyle = '#1E293B'; ctx.lineWidth = 1;
  ctx.fillStyle = '#94A3B8'; ctx.font = '10px "Segoe UI",sans-serif'; ctx.textAlign = 'right';
  const decL = (yMax - yMin <= 6) ? 1 : 0;
  for(let i = 0; i <= 4; i++){
    const v = yMin + (yMax - yMin) * (i / 4);
    const y = yOf(v, yMin, yMax);
    ctx.beginPath(); ctx.moveTo(pL, y); ctx.lineTo(pL + gw, y); ctx.stroke();
    ctx.fillText(v.toFixed(decL), pL - 5, y + 3);
  }
  if(hasRight){
    const rMin = opts.rightAxis.min, rMax = opts.rightAxis.max;
    const decR = (rMax - rMin <= 6) ? 1 : 0;
    ctx.fillStyle = opts.rightAxis.color || '#FB923C';
    ctx.textAlign = 'left';
    for(let i = 0; i <= 4; i++){
      const v = rMin + (rMax - rMin) * (i / 4);
      const y = yOf(v, rMin, rMax);
      ctx.fillText(v.toFixed(decR), pL + gw + 5, y + 3);
    }
  }
  // Grade vertical + rótulos X
  const maxN = Math.max(1, ...series.map(s => (s.data || []).length));
  ctx.strokeStyle = 'rgba(30,41,59,0.55)';
  ctx.fillStyle = '#64748B'; ctx.textAlign = 'center';
  const xMarks = [[0, maxN > 1 ? `-${maxN - 1}` : 'T0'], [0.5, maxN > 2 ? `-${Math.floor((maxN - 1) / 2)}` : ''], [1, 'Agora']];
  xMarks.forEach(([frac, txt]) => {
    const x = pL + frac * gw;
    if(frac > 0 && frac < 1){ ctx.beginPath(); ctx.moveTo(x, pT); ctx.lineTo(x, pT + gh); ctx.stroke(); }
    if(txt) ctx.fillText(txt, x, pT + gh + 14);
  });

  // Moldura dos eixos
  ctx.strokeStyle = '#334155'; ctx.lineWidth = 1.2;
  ctx.beginPath();
  ctx.moveTo(pL, pT); ctx.lineTo(pL, pT + gh); ctx.lineTo(pL + gw, pT + gh);
  if(hasRight){ ctx.moveTo(pL + gw, pT); ctx.lineTo(pL + gw, pT + gh); }
  ctx.stroke();

  // Séries: preenchimento degradê + linha + marcadores + ponto atual destacado
  series.forEach((s, sIdx) => {
    const arr = s.data || [];
    if(!arr.length) return;
    const mn = s.right && hasRight ? opts.rightAxis.min : yMin;
    const mx = s.right && hasRight ? opts.rightAxis.max : yMax;
    const pts = arr.map((v, i) => ({
      x: pL + (arr.length === 1 ? gw / 2 : (i / (arr.length - 1)) * gw),
      y: yOf(v, mn, mx),
      v
    }));

    if(s.fill !== false && sIdx === 0 && pts.length > 1){
      const grad = ctx.createLinearGradient(0, pT, 0, pT + gh);
      grad.addColorStop(0, s.color + '44');
      grad.addColorStop(1, s.color + '05');
      ctx.fillStyle = grad;
      ctx.beginPath();
      ctx.moveTo(pts[0].x, pT + gh);
      pts.forEach(p => ctx.lineTo(p.x, p.y));
      ctx.lineTo(pts[pts.length - 1].x, pT + gh);
      ctx.closePath();
      ctx.fill();
    }

    ctx.beginPath();
    ctx.strokeStyle = s.color;
    ctx.lineWidth = 2.4;
    ctx.setLineDash(s.dashed ? [6, 4] : []);
    pts.forEach((p, i) => i ? ctx.lineTo(p.x, p.y) : ctx.moveTo(p.x, p.y));
    ctx.stroke();
    ctx.setLineDash([]);

    // Marcadores discretos + destaque no último ponto
    const passo = Math.max(1, Math.floor(pts.length / 10));
    pts.forEach((p, i) => {
      if(i % passo === 0 || i === pts.length - 1){
        ctx.fillStyle = i === pts.length - 1 ? '#FFFFFF' : s.color;
        ctx.beginPath();
        ctx.arc(p.x, p.y, i === pts.length - 1 ? 4 : 2.3, 0, Math.PI * 2);
        ctx.fill();
        if(i === pts.length - 1){
          ctx.strokeStyle = s.color; ctx.lineWidth = 2;
          ctx.stroke();
        }
      }
    });
  });

  // Barra superior: Estatísticas ao vivo (Atual | Mín | Méd | Máx) + Legenda
  if(opts.statsText){
    ctx.fillStyle = '#CBD5E1';
    ctx.font = 'bold 10px "Segoe UI",sans-serif';
    ctx.textAlign = 'left';
    ctx.fillText(opts.statsText, pL, 14);
  }
  let lx = pL + gw;
  ctx.font = 'bold 10px "Segoe UI",sans-serif';
  for(let i = series.length - 1; i >= 0; i--){
    const s = series[i];
    const lastV = (s.data && s.data.length) ? s.data[s.data.length - 1] : null;
    const dec = s.dec !== undefined ? s.dec : 1;
    const txt = lastV !== null ? `${s.label}: ${Number(lastV).toFixed(dec)}${s.unit || ''}` : s.label;
    const tw = ctx.measureText(txt).width;
    ctx.fillStyle = '#F8FAFC';
    ctx.textAlign = 'right';
    ctx.fillText(txt, lx, 25);
    ctx.fillStyle = s.color;
    ctx.fillRect(lx - tw - 13, 19, 9, 4);
    lx -= tw + 22;
  }
}

function statsResumo(arr, dec, unit, metaTxt){
  if(!arr || !arr.length) return metaTxt || '';
  const mn = Math.min(...arr), mx = Math.max(...arr);
  const med = arr.reduce((a, b) => a + b, 0) / arr.length;
  return `Mín ${mn.toFixed(dec)}${unit} • Méd ${med.toFixed(dec)}${unit} • Máx ${mx.toFixed(dec)}${unit}` + (metaTxt ? ` | ${metaTxt}` : '');
}

function desenharTodosGraficos(){
  const corSaude = modoHardwareReal ? '#38BDF8' : '#F59E0B';
  drawPlot('cv-saude', [
    { label:'Saúde', data:hist.saude, color:corSaude, dec:0, unit:'%' }
  ], 0, 105, {
    band:{ min:70, max:100 },
    warnBand:{ min:50, max:70 },
    statsText: statsResumo(hist.saude, 0, '%', 'Ideal ≥70%')
  });

  const sPh = modoHardwareReal ? hist.ph.real : hist.ph.gem;
  const sEc = modoHardwareReal ? hist.ec.real : hist.ec.gem;
  drawPlot('cv-nutri', [
    { label:'pH', data:sPh, color:'#38BDF8', dec:2, unit:'' },
    { label:'EC', data:sEc, color:'#FB923C', dec:2, unit:' mS', right:true, fill:false }
  ], 4.0, 9.0, {
    band:{ min:gem.ph_min, max:gem.ph_max },
    rightAxis:{ min:0.0, max:3.5, color:'#FB923C' },
    statsText: `Meta pH ${gem.ph_min}-${gem.ph_max} | Meta EC ${gem.ec_min}-${gem.ec_max} mS`
  });

  const sAr = modoHardwareReal ? hist.temp_ar.real : hist.temp_ar.gem;
  const sAg = modoHardwareReal ? hist.temp_agua.real : hist.temp_agua.gem;
  drawPlot('cv-termico', [
    { label:'Ar', data:sAr, color:'#EF4444', dec:1, unit:'°C' },
    { label:'Água', data:sAg, color:'#2DD4BF', dec:1, unit:'°C', fill:false }
  ], 10, 40, {
    band:{ min:gem.temp_ar_min, max:gem.temp_ar_max },
    statsText: statsResumo(sAr, 1, '°C', `Meta ${gem.temp_ar_min}-${gem.temp_ar_max}°C`)
  });

  const mapa = {
    ph: { min:4, max:9, lbl:'pH', dec:2, unit:'', bMin:gem.ph_min, bMax:gem.ph_max },
    ec: { min:0, max:3.5, lbl:'EC', dec:2, unit:' mS', bMin:gem.ec_min, bMax:gem.ec_max },
    temp_ar: { min:10, max:40, lbl:'T.Ar', dec:1, unit:'°C', bMin:gem.temp_ar_min, bMax:gem.temp_ar_max },
    temp_agua: { min:10, max:35, lbl:'T.Água', dec:1, unit:'°C', bMin:gem.temp_agua_min, bMax:gem.temp_agua_max },
    umidade: { min:0, max:100, lbl:'Umid', dec:0, unit:'%', bMin:gem.umidade_min, bMax:gem.umidade_max }
  };
  const m = mapa[paramSincAtivo];
  const gArr = hist[paramSincAtivo].gem, rArr = hist[paramSincAtivo].real;
  const erro = (gArr.length && rArr.length) ? Math.abs(gArr[gArr.length - 1] - rArr[rArr.length - 1]) : 0;
  drawPlot('cv-sinc', [
    { label: 'Gêmeo', data: gArr, color:'#F59E0B', dec:m.dec, unit:m.unit },
    { label: 'ESP32', data: rArr, color:'#38BDF8', dashed:true, dec:m.dec, unit:m.unit, fill:false }
  ], m.min, m.max, {
    band:{ min:m.bMin, max:m.bMax },
    statsText: `Desvio |Δ|: ${erro.toFixed(m.dec)}${m.unit} | Meta: ${m.bMin}-${m.bMax}${m.unit}`
  });
}

async function enviarComandoESP32(pacote, logMsg){
  try{
    const r = await fetch('/api/cmd', {
      method:'POST',
      headers:{'Content-Type':'application/json'},
      body:JSON.stringify(pacote)
    });
    if(!r.ok) throw new Error('HTTP ' + r.status);
    const d = await r.json();
    aplicarTelemetriaESP32(d);
    if(logMsg) addMatrixLog(logMsg);
  }catch(e){
    addMatrixLog('[AVISO] Comando aplicado localmente no Gêmeo Digital.');
  }
}

function setModoAtuador(campo, val){
  gem[campo] = val;
  ultimoEsp[campo] = val;
  diagnosticarSimulador(0);
  atualizarInterface();
  const nomes = {0:'AUTO',1:'ON',2:'OFF'};
  enviarComandoESP32({
    cmd:'set_actuators',
    modo_luz: ultimoEsp.modo_luz,
    modo_exaustor: ultimoEsp.modo_exaustor,
    modo_bomba_agua: ultimoEsp.modo_bomba_agua
  }, `[COMANDO -> ESP32] ${campo} definido para ${nomes[val]}`);
}

function aplicarCalibracao(){
  const off = parseFloat($('in-off-ph').value) || 0.0;
  const fat = Math.max(0.1, parseFloat($('in-fat-ec').value) || 1.0);
  gem.offset_ph = off; gem.fator_ec = fat;
  enviarComandoESP32({ cmd:'set_calibration', offset_ph:off, fator_ec:fat },
    `[SUCESSO] Calibração transmitida ao ESP32! Offset pH: ${off.toFixed(2)}, Fator EC: ${fat.toFixed(2)}`);
}

function popularDropdowns(){
  const s1 = $('sel-cultivo-salvo');
  s1.innerHTML = '';
  Object.keys(cultivosSalvos).forEach(k => {
    const o = document.createElement('option'); o.value = k; o.textContent = k; s1.appendChild(o);
  });
  const s2 = $('sel-especie');
  s2.innerHTML = '';
  Object.keys(ESPECIES_BASE).forEach(k => {
    const o = document.createElement('option'); o.value = k; o.textContent = k; s2.appendChild(o);
  });
}

function carregarCultivoSalvo(nome){
  const c = cultivosSalvos[nome];
  if(!c) return;
  receitaEditando = true;
  Object.assign(gem, c, { nome_cultivo:nome });
  $('in-nome-cultivo').value = nome;
  $('sel-especie').value = c.cultura;
  $('in-fert-nome').value = c.fertilizante || 'Flex Azul + Vermelho (A+B)';
  $('in-fert-taxa').value = c.taxa_ab || 0.84;
  $('in-vol-litros').value = Number(c.volume_litros || 10.0).toFixed(1);
  diagnosticarSimulador(0);
  atualizarInterface();
  addMatrixLog(`[INFO] Cultivo '${nome}' carregado com sucesso!`);
}

function excluirCultivoSalvo(){
  const nome = $('sel-cultivo-salvo').value;
  const chaves = Object.keys(cultivosSalvos);
  if(!nome || chaves.length <= 1){
    alert('Mantenha pelo menos 1 cultivo salvo no sistema.');
    return;
  }
  if(!confirm(`Excluir o cultivo salvo "${nome}"?`)) return;
  delete cultivosSalvos[nome];
  persistirStorageLocal();
  popularDropdowns();
  const prox = Object.keys(cultivosSalvos)[0];
  $('sel-cultivo-salvo').value = prox;
  carregarCultivoSalvo(prox);
  addMatrixLog(`[INFO] Cultivo '${nome}' excluído.`);
}

function excluirEspecieCustom(){
  const nome = $('sel-especie').value;
  if(!nome) return;
  if(ESPECIES_PADRAO_KEYS.includes(nome)){
    alert(`"${nome}" é uma espécie padrão de fábrica. Você pode excluir apenas espécies customizadas.`);
    return;
  }
  if(!confirm(`Excluir a espécie "${nome}"?`)) return;
  delete ESPECIES_BASE[nome];
  persistirStorageLocal();
  popularDropdowns();
  $('sel-especie').value = 'ALFACE';
  selecionarEspecie('ALFACE');
  addMatrixLog(`[INFO] Espécie '${nome}' excluída.`);
}

function selecionarEspecie(espNome){
  const base = ESPECIES_BASE[espNome];
  if(!base) return;
  receitaEditando = true;
  Object.assign(gem, base, { cultura:espNome });
  $('in-vol-litros').value = Number(gem.volume_litros || 10.0).toFixed(1);
  diagnosticarSimulador(0);
  atualizarInterface();
  addMatrixLog(`[INFO] Espécie carregada: ${espNome} (Metas aplicadas)`);
}

function novoCultivoLimpo(){
  receitaEditando = true;
  $('in-nome-cultivo').value = 'Novo Cultivo #01';
  selecionarEspecie('ALFACE');
  mudarFase('VEGETATIVO');
  addMatrixLog('[INFO] Formulário restaurado para o padrão.');
}

function mudarFase(novaFase){
  receitaEditando = true;
  gem.fase = novaFase;
  if(novaFase === 'MUDA'){ gem.fotoperiodo = 14; gem.ec_min = 0.6; gem.ec_max = 1.0; gem.umidade_min = 65; gem.umidade_max = 85; }
  else if(novaFase === 'FLORACAO'){ gem.fotoperiodo = 12; gem.ec_min = 1.4; gem.ec_max = 2.2; gem.umidade_min = 50; gem.umidade_max = 70; }
  else { gem.fotoperiodo = 16; gem.ec_min = 1.0; gem.ec_max = 1.8; gem.umidade_min = 50; gem.umidade_max = 80; }
  diagnosticarSimulador(0);
  atualizarInterface();
}

function abrirModal(id){
  if(id === 'modal-auto'){
    $('m-foto').value = gem.fotoperiodo;
    $('m-hora').value = gem.inicio_luz;
    $('m-min').value = gem.inicio_minuto || 0;
    $('m-bon').value = gem.bomba_on;
    $('m-boff').value = gem.bomba_off;
  } else if(id === 'modal-metas'){
    $('m-ph-min').value = gem.ph_min; $('m-ph-max').value = gem.ph_max;
    $('m-ec-min').value = gem.ec_min; $('m-ec-max').value = gem.ec_max;
    $('m-tar-min').value = gem.temp_ar_min; $('m-tar-max').value = gem.temp_ar_max;
    $('m-tag-min').value = gem.temp_agua_min; $('m-tag-max').value = gem.temp_agua_max;
    $('m-umi-min').value = gem.umidade_min; $('m-umi-max').value = gem.umidade_max;
  }
  $(id).classList.add('open');
}
function fecharModais(){
  document.querySelectorAll('.modal-backdrop').forEach(m => m.classList.remove('open'));
}

function salvarModalAutomacao(){
  const numF = (id, def) => { const v = parseFloat($(id).value); return Number.isNaN(v) ? def : v; };
  const numI = (id, def) => { const v = parseInt($(id).value, 10); return Number.isNaN(v) ? def : v; };
  receitaEditando = true;
  gem.fotoperiodo = Math.max(0, Math.min(24, numF('m-foto', 16)));
  gem.inicio_luz = Math.max(0, Math.min(23, numI('m-hora', 6)));
  gem.inicio_minuto = Math.max(0, Math.min(59, numI('m-min', 0)));
  gem.bomba_on = Math.max(1, numI('m-bon', 15));
  gem.bomba_off = Math.max(0, numI('m-boff', 15));
  fecharModais();
  diagnosticarSimulador(0);
  atualizarInterface();
}

function salvarModalMetas(){
  receitaEditando = true;
  gem.ph_min = parseFloat($('m-ph-min').value); gem.ph_max = parseFloat($('m-ph-max').value);
  gem.ec_min = parseFloat($('m-ec-min').value); gem.ec_max = parseFloat($('m-ec-max').value);
  gem.temp_ar_min = parseFloat($('m-tar-min').value); gem.temp_ar_max = parseFloat($('m-tar-max').value);
  gem.temp_agua_min = parseFloat($('m-tag-min').value); gem.temp_agua_max = parseFloat($('m-tag-max').value);
  gem.umidade_min = parseFloat($('m-umi-min').value); gem.umidade_max = parseFloat($('m-umi-max').value);
  fecharModais();
  diagnosticarSimulador(0);
  atualizarInterface();
}

function salvarNovaEspecie(){
  const nome = ($('m-esp-nome').value || '').trim().toUpperCase();
  if(!nome) return;
  const phMin = parseFloat($('m-esp-ph-min').value) || 5.8;
  const phMax = parseFloat($('m-esp-ph-max').value) || 6.5;
  const ecMin = parseFloat($('m-esp-ec-min').value) || 1.2;
  const ecMax = parseFloat($('m-esp-ec-max').value) || 2.0;
  const tarMin = parseFloat($('m-esp-tar-min').value) || 18;
  const tarMax = parseFloat($('m-esp-tar-max').value) || 28;
  const tagMin = parseFloat($('m-esp-tag-min').value) || 18;
  const tagMax = parseFloat($('m-esp-tag-max').value) || 24;
  const umiMin = parseFloat($('m-esp-umi-min').value) || 55;
  const umiMax = parseFloat($('m-esp-umi-max').value) || 80;
  const foto = Math.max(0, Math.min(24, parseFloat($('m-esp-foto').value) || 16));
  const vol = Math.max(0.5, Math.min(500, parseFloat($('m-esp-vol').value) || 10.0));
  if(phMin > phMax || ecMin > ecMax || tarMin > tarMax || tagMin > tagMax || umiMin > umiMax){
    alert('Verifique os limites: nenhum valor mínimo pode ser maior que o máximo.');
    return;
  }
  ESPECIES_BASE[nome] = {
    ph_min:phMin, ph_max:phMax, ec_min:ecMin, ec_max:ecMax,
    temp_ar_min:tarMin, temp_ar_max:tarMax, temp_agua_min:tagMin, temp_agua_max:tagMax,
    umidade_min:umiMin, umidade_max:umiMax, fotoperiodo:foto, volume_litros:vol
  };
  persistirStorageLocal();
  popularDropdowns();
  $('sel-especie').value = nome;
  selecionarEspecie(nome);
  fecharModais();
  addMatrixLog(`[SUCESSO] Nova espécie '${nome}' cadastrada com todas as condições ideais!`);
}

function aplicarCorrecaoSimulador(){
  if(modoHardwareReal){
    alert('No Modo ESP32 real, faça a dosagem física no reservatório seguindo as quantidades do Guia Nutricional.');
    return;
  }
  gem.ec = Number(((gem.ec_min + gem.ec_max) / 2).toFixed(2));
  gem.ph = Number(((gem.ph_min + gem.ph_max) / 2).toFixed(2));
  sincronizarSliders(gem);
  diagnosticarSimulador(0);
  atualizarInterface();
  addMatrixLog(`[DOSAGEM SIMULADOR] Solução corrigida -> pH=${gem.ph.toFixed(2)}, EC=${gem.ec.toFixed(2)}`);
}

function salvarReceitaLocal(){
  const nome = ($('in-nome-cultivo').value || 'Cultivo #01').trim();
  gem.cultura = $('sel-especie').value || 'ALFACE';
  gem.volume_litros = Math.max(0.5, Math.min(500, parseFloat($('in-vol-litros').value) || 10.0));
  cultivosSalvos[nome] = {
    ...gem,
    fertilizante: $('in-fert-nome').value,
    taxa_ab: parseFloat($('in-fert-taxa').value) || 0.84
  };
  persistirStorageLocal();
  popularDropdowns();
  $('sel-cultivo-salvo').value = nome;
  atualizarInterface();
  addMatrixLog(`[SUCESSO] Cultivo '${nome}' salvo localmente (${gem.volume_litros.toFixed(1)}L)!`);
}

function sincronizarReceitaESP32(){
  receitaEditando = false;
  gem.cultura = $('sel-especie').value || 'ALFACE';
  gem.volume_litros = Math.max(0.5, Math.min(500, parseFloat($('in-vol-litros').value) || 10.0));
  enviarComandoESP32({
    cmd:'set_config',
    cultura: gem.cultura,
    fase: gem.fase,
    ph_min: gem.ph_min, ph_max: gem.ph_max,
    ec_min: gem.ec_min, ec_max: gem.ec_max,
    temp_ar_min: gem.temp_ar_min, temp_ar_max: gem.temp_ar_max,
    temp_agua_min: gem.temp_agua_min, temp_agua_max: gem.temp_agua_max,
    umidade_min: gem.umidade_min, umidade_max: gem.umidade_max,
    fotoperiodo: gem.fotoperiodo,
    inicio_luz: gem.inicio_luz,
    inicio_minuto: gem.inicio_minuto || 0,
    bomba_on: gem.bomba_on,
    bomba_off: gem.bomba_off,
    volume_litros: gem.volume_litros
  }, `[SUCESSO] Receita '${gem.cultura}' (${gem.volume_litros.toFixed(1)}L) sincronizada com o ESP32 via Wi-Fi!`);
}

function sincronizarRelogioRTC(){
  const now = new Date();
  enviarComandoESP32({
    cmd:'set_clock',
    hora:now.getHours(), minuto:now.getMinutes(), segundo:now.getSeconds()
  }, `[RTC -> ESP32] Horário sincronizado: ${now.toLocaleTimeString('pt-BR')}`);
}

function solicitarTelemetriaAgora(){
  enviarComandoESP32({ cmd:'sync_request' }, '[WIFI -> ESP32] Solicitação de telemetria imediata enviada.');
}

async function salvarWifiNVS(){
  const ssid = $('in-wifi-ssid').value.trim();
  const senha = $('in-wifi-pass').value;
  if(!ssid){ alert('Informe o SSID da rede Wi-Fi.'); return; }
  try{
    await fetch('/api/wifi', { method:'POST', headers:{'Content-Type':'application/json'}, body:JSON.stringify({ssid,senha}) });
    addMatrixLog(`[WIFI] Credenciais salvas para '${ssid}'. Reiniciando ESP32...`);
    setTimeout(() => fetch('/api/reboot', { method:'POST' }).catch(()=>{}), 400);
  }catch(e){ addMatrixLog('[ERRO] Falha ao salvar Wi-Fi.'); }
}

function reiniciarESP32(){
  if(!confirm('Reiniciar o ESP32 agora?')) return;
  fetch('/api/reboot', { method:'POST' }).catch(()=>{});
  addMatrixLog('[SISTEMA] Reiniciando ESP32...');
}

function exportarLogsCSV(){
  const hdr = 'Timestamp,Saude,TempAr,UmidAr,TempAgua,pH,EC\n';
  const csv = hdr + logsCSV.map(r => r.join(',')).join('\n');
  const a = document.createElement('a');
  a.href = URL.createObjectURL(new Blob([csv], {type:'text/csv;charset=utf-8'}));
  a.download = 'telemetria_horta.csv';
  a.click();
  addMatrixLog('[SUCESSO] Relatório CSV exportado.');
}

function aplicarTelemetriaESP32(d){
  ultimoEsp = { ...ultimoEsp, ...d };
  if(!receitaSincronizadaInicial || modoHardwareReal){
    const sincronizarReceita = !receitaSincronizadaInicial || !receitaEditando;
    receitaSincronizadaInicial = true;
    if(sincronizarReceita){
      ['cultura','fase','ph_min','ph_max','ec_min','ec_max','temp_ar_min','temp_ar_max','temp_agua_min','temp_agua_max','umidade_min','umidade_max','fotoperiodo','inicio_luz','inicio_minuto','bomba_on','bomba_off','volume_litros'].forEach(k => {
        if(d[k] !== undefined) gem[k] = d[k];
      });
      if(d.volume_litros !== undefined && document.activeElement !== $('in-vol-litros')) $('in-vol-litros').value = Number(d.volume_litros).toFixed(1);
    }
    ['modo_luz','modo_exaustor','modo_bomba_agua','offset_ph','fator_ec'].forEach(k => {
      if(d[k] !== undefined) gem[k] = d[k];
    });
    if(document.activeElement !== $('in-off-ph')) $('in-off-ph').value = Number(d.offset_ph ?? 0).toFixed(1);
    if(document.activeElement !== $('in-fat-ec')) $('in-fat-ec').value = Number(d.fator_ec ?? 1).toFixed(2);
  }
  if(modoHardwareReal){
    ['temperatura_ar','umidade_ar','temperatura_agua','ph','ec','nivel_agua','saude','dia_cultivo','luz','exaustor','bomba_agua','bomba_ar'].forEach(k => {
      if(d[k] !== undefined) gem[k] = d[k];
    });
    sincronizarSliders(d);
  }
  registrarHistorico();
  atualizarInterface();
}

async function carregarHistoricoInicial(){
  try{
    const r = await fetch('/api/history');
    if(!r.ok) return;
    const h = await r.json();
    if(Array.isArray(h.ph) && h.ph.length){ hist.ph.real = [...h.ph]; hist.ph.gem = [...h.ph]; }
    if(Array.isArray(h.ec) && h.ec.length){ hist.ec.real = [...h.ec]; hist.ec.gem = [...h.ec]; }
    if(Array.isArray(h.temp_ar) && h.temp_ar.length){ hist.temp_ar.real = [...h.temp_ar]; hist.temp_ar.gem = [...h.temp_ar]; }
    if(Array.isArray(h.umidade_ar) && h.umidade_ar.length){ hist.umidade.real = [...h.umidade_ar]; hist.umidade.gem = [...h.umidade_ar]; }
  }catch(e){}
}

async function cicloPolling(){
  if(demonstracaoAtiva && !modoHardwareReal){
    const vel = parseInt($('sl-vel').value, 10) || 1;
    avancarTempo(vel);
  }
  try{
    const r = await fetch('/api/status', { cache:'no-store' });
    if(!r.ok) throw new Error();
    const d = await r.json();
    aplicarTelemetriaESP32(d);
  }catch(e){
    if(modoHardwareReal){
      $('lbl-status-esp').textContent = '● RECONECTANDO AO ESP32...';
    }
  }
}

window.addEventListener('resize', desenharTodosGraficos);
popularDropdowns();
aplicarTemaModo();
sincronizarSliders(gem);
atualizarInterface();
carregarHistoricoInicial().then(cicloPolling);
setInterval(cicloPolling, 2000);
</script>
</body>
</html>)HORTA_HTML";

#endif
