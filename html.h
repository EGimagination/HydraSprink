constexpr char INDEX_HTML[] PROGMEM = R"HTMLRAW(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>HydraSprink</title>
<meta name="theme-color" content="#0a0f1a">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black">
<meta name="apple-mobile-web-app-title" content="HydraSprink">
<link rel="apple-touch-icon" href="/icon.png">
<link rel="icon" href="/icon.png">
<link rel="manifest" href="/manifest.webmanifest">
<link href="https://fonts.googleapis.com/css2?family=Space+Mono:wght@400;700&family=DM+Sans:wght@300;400;500;700&display=swap" rel="stylesheet" media="print" onload="this.media='all'">
<style>
:root{--bg:#0a0f1a;--surface:#111827;--surface2:#1a2436;--border:#1e3050;--accent:#00d4aa;--accent2:#0ea5e9;--danger:#f43f5e;--warn:#f59e0b;--text:#e2e8f0;--muted:#64748b;--mono:'Space Mono',monospace;--body:'DM Sans',sans-serif;}
*{box-sizing:border-box;margin:0;padding:0}
body{background:var(--bg);color:var(--text);font-family:var(--body);min-height:100vh;padding-bottom:60px}
body::before{content:'';position:fixed;inset:0;background-image:linear-gradient(rgba(0,212,170,.03)1px,transparent 1px),linear-gradient(90deg,rgba(0,212,170,.03)1px,transparent 1px);background-size:40px 40px;pointer-events:none;z-index:0}
header{position:sticky;top:0;z-index:100;background:rgba(10,15,26,.96);backdrop-filter:blur(12px);border-bottom:1px solid var(--border);padding:0 24px;display:flex;align-items:center;justify-content:space-between;height:64px}
.logo{font-family:var(--mono);font-size:1.1rem;color:var(--accent);letter-spacing:.05em}
.htime{font-family:var(--mono);font-size:.85rem;color:var(--accent)}
.hdate{font-family:var(--mono);font-size:.7rem;color:var(--muted)}
.tabs{display:flex;padding:0 24px;background:var(--surface);border-bottom:1px solid var(--border);overflow-x:auto}
.tab{font-family:var(--mono);font-size:.72rem;letter-spacing:.08em;text-transform:uppercase;padding:14px 20px;cursor:pointer;color:var(--muted);border-bottom:2px solid transparent;white-space:nowrap;transition:all .2s;background:none;border-top:none;border-left:none;border-right:none}
.tab:hover{color:var(--text)}
.tab.active{color:var(--accent);border-bottom-color:var(--accent)}
.panel{display:none;padding:28px 24px;max-width:960px;margin:0 auto}
.panel.active{display:block}
.stitle{font-family:var(--mono);font-size:.65rem;letter-spacing:.15em;text-transform:uppercase;color:var(--muted);margin-bottom:16px;display:flex;align-items:center;gap:10px}
.stitle::after{content:'';flex:1;height:1px;background:var(--border)}
.card{background:var(--surface);border:1px solid var(--border);border-radius:12px;padding:20px;margin-bottom:16px}
.cgrid{display:grid;grid-template-columns:repeat(auto-fill,minmax(210px,1fr));gap:16px;margin-bottom:28px}
.zcard{background:var(--surface);border:1px solid var(--border);border-radius:14px;padding:20px;display:flex;flex-direction:column;gap:14px;transition:border-color .3s,box-shadow .3s;position:relative;overflow:hidden}
.zcard.on{border-color:var(--accent);box-shadow:0 0 24px rgba(0,212,170,.12)}
.zcard.on::before{content:'';position:absolute;top:0;left:0;right:0;height:3px;background:linear-gradient(90deg,var(--accent),var(--accent2))}
.zhdr{display:flex;align-items:center;justify-content:space-between}
.zname-input{background:none;border:none;border-bottom:1px solid transparent;color:var(--text);font-family:var(--body);font-weight:700;font-size:.95rem;width:100%;outline:none;cursor:text;transition:border-color .2s}
.zname-input:focus{border-bottom-color:var(--accent)}
.btn.zname-save{display:none;padding:4px 10px;min-height:0;margin:0 8px;flex-shrink:0;font-size:.65rem}
.btn.zname-save.dirty{display:inline-block}
.znum{font-family:var(--mono);font-size:.65rem;color:var(--muted);background:var(--surface2);border-radius:4px;padding:2px 6px;margin-left:8px;flex-shrink:0}
.dot{width:8px;height:8px;border-radius:50%;background:var(--muted);transition:background .3s;flex-shrink:0}
.dot.on{background:var(--accent);box-shadow:0 0 8px var(--accent)}
.zctrl{display:flex;gap:8px;flex-wrap:wrap}
.btn{padding:8px 14px;border-radius:7px;border:1px solid var(--border);background:var(--surface2);color:var(--text);font-family:var(--mono);font-size:.7rem;letter-spacing:.05em;cursor:pointer;transition:all .15s;white-space:nowrap}
.btn:hover{border-color:var(--accent);color:var(--accent)}
.btn.danger{border-color:var(--danger);color:var(--danger)}
.btn.danger:hover{background:rgba(244,63,94,.1)}
.btn.primary{background:var(--accent);color:#000;border-color:var(--accent);font-weight:700}
.btn.primary:hover{filter:brightness(1.1)}
.trow{display:flex;gap:6px;align-items:center}
.trow input[type=number]{width:62px;background:var(--surface2);border:1px solid var(--border);color:var(--text);border-radius:6px;padding:6px 8px;font-family:var(--mono);font-size:.75rem;outline:none;text-align:center}
.trow input[type=number]:focus{border-color:var(--accent)}
.tlbl{font-family:var(--mono);font-size:.65rem;color:var(--muted)}
.cdown{font-family:var(--mono);font-size:.75rem;color:var(--accent);min-height:16px}
.wcrd{background:var(--surface);border:1px solid var(--border);border-radius:14px;padding:24px;display:flex;align-items:flex-start;gap:24px;margin-bottom:28px;flex-wrap:wrap}
.wtemp{font-family:var(--mono);font-size:2rem;font-weight:700;color:var(--accent2)}
.wdesc{color:var(--muted);font-size:.9rem;text-transform:capitalize;margin-top:4px}
.wrow{display:flex;gap:20px;margin-top:10px;flex-wrap:wrap}
.wlbl{font-family:var(--mono);font-size:.7rem;color:var(--muted)}
.wlbl span{color:var(--text)}
.stbl{width:100%;border-collapse:collapse;font-size:.82rem}
.stbl th{font-family:var(--mono);font-size:.6rem;letter-spacing:.1em;text-transform:uppercase;color:var(--muted);padding:8px 12px;text-align:left;border-bottom:1px solid var(--border)}
.stbl td{padding:10px 12px;border-bottom:1px solid rgba(30,48,80,.5);vertical-align:middle}
.stbl tr:hover td{background:rgba(0,212,170,.03)}
.dchips{display:flex;gap:4px;flex-wrap:wrap}
.dchip{font-family:var(--mono);font-size:.6rem;padding:2px 6px;border-radius:4px;background:var(--surface2);border:1px solid var(--border);color:var(--muted)}
.dchip.on{background:rgba(0,212,170,.15);border-color:var(--accent);color:var(--accent)}
.fgrid{display:grid;grid-template-columns:repeat(auto-fill,minmax(140px,1fr));gap:12px;margin-bottom:16px}
.ff{display:flex;flex-direction:column;gap:6px;margin-bottom:12px}
.ff label{font-family:var(--mono);font-size:.6rem;letter-spacing:.1em;text-transform:uppercase;color:var(--muted)}
.ff input,.ff select{background:var(--surface2);border:1px solid var(--border);color:var(--text);border-radius:7px;padding:8px 10px;font-family:var(--mono);font-size:.75rem;outline:none;width:100%}
.ff input:focus,.ff select:focus{border-color:var(--accent)}
.dsel{display:flex;gap:6px;flex-wrap:wrap}
.dtog{width:34px;height:34px;border-radius:7px;border:1px solid var(--border);background:var(--surface2);color:var(--muted);font-family:var(--mono);font-size:.65rem;cursor:pointer;transition:all .15s;display:inline-flex;align-items:center;justify-content:center}
.dtog.sel{background:rgba(0,212,170,.2);border-color:var(--accent);color:var(--accent)}
.otadrop{border:2px dashed var(--border);border-radius:14px;padding:40px;text-align:center;transition:border-color .2s;cursor:pointer}
.otadrop:hover{border-color:var(--accent)}
.otadrop input[type=file]{display:none}
.pbar{width:100%;height:6px;background:var(--surface2);border-radius:3px;margin-top:20px;overflow:hidden;display:none}
.pfill{height:100%;background:linear-gradient(90deg,var(--accent),var(--accent2));width:0;transition:width .3s}
.otamsg{font-family:var(--mono);font-size:.75rem;color:var(--accent);margin-top:12px;min-height:20px}
/* Unit toggle */
.sw{position:relative;display:inline-block;width:50px;height:26px;flex-shrink:0}
.sw input{opacity:0;width:0;height:0}
.swslide{position:absolute;cursor:pointer;inset:0;background:var(--surface2);border:1px solid var(--border);transition:.3s;border-radius:26px}
.swslide:before{position:absolute;content:"";height:18px;width:18px;left:3px;bottom:3px;background:var(--muted);transition:.3s;border-radius:50%}
.sw input:checked + .swslide{background:rgba(0,212,170,.2);border-color:var(--accent)}
.sw input:checked + .swslide:before{transform:translateX(24px);background:var(--accent)}
.ulbl{font-family:var(--mono);font-size:.78rem;transition:color .2s}
/* Zone card extras */
.zctl{display:flex;gap:8px;flex-wrap:wrap;align-items:center}
.zout{font-family:var(--mono);font-size:.68rem;color:var(--muted);margin-top:-8px}
.zout.bad{color:var(--danger)}
.hint{font-size:.78rem;line-height:1.5;color:#8ea0b8;margin-top:10px}
.note{border:1px solid var(--warn);color:var(--warn);background:rgba(245,158,11,.08);border-radius:10px;padding:12px 14px;margin-bottom:16px;font-size:.84rem;line-height:1.5}
.note.err{border-color:var(--danger);color:#ff8fa3;background:rgba(244,63,94,.08)}
[hidden]{display:none !important}
/* Collapsible sections */
.acc{background:var(--surface);border:1px solid var(--border);border-radius:12px;margin-bottom:10px}
.acc summary{display:flex;align-items:center;gap:12px;padding:16px 18px;cursor:pointer;list-style:none;font-weight:500;font-size:.95rem}
.acc summary::-webkit-details-marker{display:none}
.acc summary span{margin-left:auto;font-size:.78rem;font-weight:400;color:#8ea0b8;text-align:right}
.acc summary::after{content:'';flex:none;width:7px;height:7px;border:solid #8ea0b8;border-width:0 2px 2px 0;transform:rotate(45deg);margin:-4px 3px 0 0;transition:transform .2s}
.acc[open] summary::after{transform:rotate(-135deg);margin-top:4px}
.acc summary:focus-visible{outline:2px solid var(--accent2);outline-offset:2px;border-radius:12px}
.accb{padding:2px 18px 18px}
.brow{display:flex;gap:8px;flex-wrap:wrap;align-items:center;margin-top:12px}
.chk{display:flex;gap:10px;align-items:center;font-size:.88rem;margin:4px 0 12px;cursor:pointer}
.chk input{width:20px;height:20px;accent-color:var(--accent);flex:none}
a.btn{text-decoration:none;display:inline-flex;align-items:center}
/* PIN screen */
.lock{position:fixed;inset:0;z-index:500;background:var(--bg);display:flex;align-items:center;justify-content:center;padding:24px}
.lock form{width:100%;max-width:300px;text-align:center}
.lock .logo{font-size:1.5rem;margin-bottom:24px}
.lock input{width:100%;background:var(--surface2);border:1px solid var(--border);color:var(--text);border-radius:10px;padding:14px;font-family:var(--mono);font-size:1.3rem;text-align:center;letter-spacing:.2em;outline:none;margin-bottom:12px}
.lock input:focus{border-color:var(--accent)}
.lock .btn{width:100%;min-height:48px}
.lock p{min-height:22px;margin-top:12px;font-size:.85rem;color:#ff8fa3}
/* Groups */
.grow{display:flex;gap:10px;align-items:center;flex-wrap:wrap;padding:12px 0;border-bottom:1px solid rgba(30,48,80,.6)}
.grow:first-child{padding-top:0}
.gname{flex:1 1 170px;min-width:0}
.gname b{font-size:.95rem}
.gname small{display:block;font-size:.78rem;color:#8ea0b8;margin-top:2px;line-height:1.4}
.grow.on .gname b{color:var(--accent)}
.gchip{padding:9px 12px;border-radius:8px;border:1px solid var(--border);background:var(--surface2);color:var(--text);font-family:var(--body);font-size:.84rem;cursor:pointer}
.gchip.sel{background:rgba(0,212,170,.2);border-color:var(--accent);color:var(--accent)}
.zmore{background:none;border:none;color:#8ea0b8;font-family:var(--body);font-size:.78rem;cursor:pointer;padding:6px 0;text-align:left;text-decoration:underline;text-underline-offset:3px}
.zopt{border-top:1px solid var(--border);padding-top:12px}
.zopt label{font-size:.82rem}
.zopt .trow{margin-bottom:10px;flex-wrap:wrap}
.sacts{display:flex;gap:8px;align-items:center;justify-content:flex-end}
.months{display:grid;grid-template-columns:repeat(auto-fill,minmax(78px,1fr));gap:10px;margin-bottom:4px}
.months .ff{margin-bottom:0}
.inrow{border-bottom:1px solid rgba(30,48,80,.6);padding:12px 0}
.inrow b{font-family:var(--mono);font-size:.75rem;color:var(--accent);display:block;margin-bottom:8px}
.inrow .addx select{flex-basis:140px}
.pin.in{background:rgba(245,158,11,.18);border-color:var(--warn)}
.legend .li{background:rgba(245,158,11,.18);border-color:var(--warn)}
/* Outputs tab */
.chipname{font-family:var(--mono);font-size:1.25rem;font-weight:700;color:var(--accent)}
.chipinfo{font-family:var(--mono);font-size:.72rem;color:#8ea0b8;margin:4px 0 18px}
.pinmap{display:grid;grid-template-columns:repeat(auto-fill,minmax(52px,1fr));gap:6px}
.pin{height:48px;border-radius:8px;border:1px solid var(--border);background:var(--surface2);color:var(--text);font-family:var(--mono);font-size:.85rem;line-height:1.15;cursor:pointer;padding:0;transition:border-color .15s}
.pin small{display:block;font-size:.6rem;color:#8ea0b8}
.pin:hover{border-color:var(--accent)}
.pin:focus-visible,.btn:focus-visible,.tab:focus-visible,.pol:focus-visible{outline:2px solid var(--accent2);outline-offset:2px}
.pin.zone{background:var(--accent);border-color:var(--accent);color:#04251d;font-weight:700}
.pin.zone small{color:#04251d}
.pin.bus{background:rgba(14,165,233,.22);border-color:var(--accent2)}
.pin.bus small{color:#7dd3fc}
.legend{display:flex;flex-wrap:wrap;gap:6px 16px;margin-top:14px;font-size:.75rem;color:#8ea0b8}
.legend i{display:inline-block;width:12px;height:12px;border-radius:3px;border:1px solid var(--border);background:var(--surface2);margin-right:6px;vertical-align:-2px}
.legend .lz{background:var(--accent);border-color:var(--accent)}
.legend .lb{background:rgba(14,165,233,.22);border-color:var(--accent2)}
.orow{display:grid;grid-template-columns:minmax(120px,1.1fr) 3fr auto auto;gap:10px;align-items:center;padding:10px 0;border-bottom:1px solid rgba(30,48,80,.6)}
.orow:last-child{border-bottom:none}
.orow.flash{background:rgba(0,212,170,.1)}
.oname{font-size:.88rem;font-weight:500;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.oname b{font-family:var(--mono);font-size:.75rem;color:var(--accent);margin-right:8px}
.osel{display:flex;gap:6px}
.osel select,.addx select{flex:1 1 76px;min-width:0;background:var(--surface2);border:1px solid var(--border);color:var(--text);border-radius:7px;padding:8px;font-family:var(--mono);font-size:.75rem;outline:none}
.osel select:first-child{flex-basis:124px}
.osel select:focus,.addx select:focus{border-color:var(--accent)}
.pol{flex:0 0 auto;padding:8px 10px;border-radius:7px;border:1px solid var(--border);background:none;color:var(--text);font-family:var(--mono);font-size:.7rem;cursor:pointer}
.addx{display:flex;gap:8px;flex-wrap:wrap;align-items:center}
.found{display:flex;gap:6px;flex-wrap:wrap;margin-top:12px;font-family:var(--mono);font-size:.75rem}
.found span{padding:4px 8px;border-radius:6px;border:1px solid var(--accent2);color:#7dd3fc}
.savebar{position:sticky;bottom:12px;z-index:50;display:flex;gap:10px;flex-wrap:wrap;align-items:center;background:var(--surface2);border:1px solid var(--accent);border-radius:12px;padding:12px 14px;box-shadow:0 8px 30px rgba(0,0,0,.5)}
.savebar.err{border-color:var(--danger)}
.savebar p{flex:1 1 260px;font-size:.84rem;line-height:1.4}
.toast{position:fixed;bottom:24px;right:24px;background:var(--surface2);border:1px solid var(--accent);color:var(--text);padding:12px 20px;border-radius:10px;font-family:var(--mono);font-size:.75rem;z-index:999;transform:translateY(80px);opacity:0;transition:all .3s;pointer-events:none}
.toast.show{transform:translateY(0);opacity:1}
.toast.err{border-color:var(--danger)}
@media(max-width:600px){
  /* Panel */
  .panel{padding:16px 12px}
  /* Zone grid — single column on small phones */
  .cgrid{grid-template-columns:1fr}
  /* Buttons — 44px min tap target (Apple HIG) */
  .btn{min-height:44px;padding:10px 16px;font-size:.75rem}
  /* Inline Save button stays compact even on mobile */
  .btn.zname-save{min-height:36px;padding:8px 12px;font-size:.7rem}
  /* Tabs — tighter so all 6 fit without scrolling */
  .tabs{padding:0 4px}
  .tab{flex:1;padding:14px 3px;font-size:.62rem;letter-spacing:0}
  /* Zone cards — controls on one line, so long lists stay short */
  .zcard{padding:14px;gap:10px}
  .zctl{flex-wrap:nowrap}
  .zctl .btn{padding:10px 11px}
  .zout{margin-top:-6px}
  .cdown:empty{display:none}
  .lock input{font-size:1.3rem !important}
  .gchip{min-height:44px}
  .zmore{min-height:36px}
  .sched-cards .btn{min-height:44px}
  /* Outputs */
  .orow{grid-template-columns:1fr auto auto;gap:8px 6px;padding:12px 0}
  .addx select{flex-basis:120px}
  .card.qa-bar{align-items:stretch !important}
  .orow .osel{grid-column:1/-1;order:3}
  .osel select,.pol{min-height:44px}
  .savebar .btn{flex:1}
  /* Header — hide date, keep time */
  .hdate{display:none}
  /* Inputs/selects — 16px prevents iOS auto-zoom on focus */
  input,select,textarea{font-size:16px !important}
  .ff input,.ff select{font-size:16px !important}
  .trow input[type=number]{font-size:16px !important}
  /* Quick actions — stack vertically */
  .card.qa-bar{flex-direction:column;align-items:stretch;gap:10px}
  .card.qa-bar .qa-seq{display:flex;gap:8px;align-items:center}
  .card.qa-bar span[style*="border"]{display:none}
  /* Settings city/country — single column */
  .city-grid{grid-template-columns:1fr !important}
  /* Schedule cards on mobile (toggled by JS) */
  .stbl-wrap{display:none}
  .sched-cards{display:block}
  /* Toast — full width bottom */
  .toast{left:12px;right:12px;bottom:16px;text-align:center}
  /* Weather card */
  .wcrd{padding:16px;gap:12px}
  .wtemp{font-size:1.6rem}
  /* OTA drop zone — less padding */
  .otadrop{padding:24px 16px}
  /* fgrid — single column */
  .fgrid{grid-template-columns:1fr}
}
@media(min-width:601px){
  /* Desktop: schedule cards hidden, table shown */
  .stbl-wrap{display:block}
  .sched-cards{display:none}
}
</style>
</head>
<body>

<div class="lock" id="lock" hidden>
  <form onsubmit="return unlock()">
    <div class="logo">HydraSprink</div>
    <input type="password" id="lockPin" inputmode="numeric" autocomplete="current-password" aria-label="PIN" placeholder="PIN">
    <button class="btn primary">Unlock</button>
    <p id="lockMsg" role="alert"></p>
  </form>
</div>

<header>
  <div class="logo">HydraSprink</div>
  <div style="text-align:right">
    <div class="htime" id="htime">--:--:--</div>
    <div class="hdate" id="hdate"></div>
  </div>
</header>

<div class="tabs">
  <button class="tab active" onclick="showTab('zones')"     id="tab-zones">Zones</button>
  <button class="tab"        onclick="showTab('weather')"   id="tab-weather">Weather</button>
  <button class="tab"        onclick="showTab('schedules')" id="tab-schedules">Schedules</button>
  <button class="tab"        onclick="showTab('outputs')"   id="tab-outputs">Outputs</button>
  <button class="tab"        onclick="showTab('settings')"  id="tab-settings">Settings</button>
  <button class="tab"        onclick="showTab('ota')"       id="tab-ota">Firmware</button>
</div>

<!-- ══════════════════ ZONES ══════════════════ -->
<div class="panel active" id="panel-zones">
  <div id="setupCard" class="card" hidden>
    <p style="font-weight:700;margin-bottom:6px">Pick your board to get started</p>
    <p class="hint" style="margin:0 0 14px">No outputs are set up yet, so no pins are being driven. Choose your board and the right pins are filled in for you.</p>
    <button class="btn primary" onclick="showTab('outputs')">Set up outputs</button>
  </div>
  <div id="zoneArea">
    <p class="stitle">Quick Actions</p>
    <div class="card qa-bar" style="display:flex;gap:12px;flex-wrap:wrap;align-items:center;margin-bottom:28px">
      <button class="btn danger" onclick="stopAll()">Stop All Zones</button>
      <span style="color:var(--border)">|</span>
      <div class="qa-seq" id="seqIdle" style="display:flex;gap:8px;align-items:center;flex-wrap:wrap">
        <span style="font-size:.8rem;color:#8ea0b8">Sequence:</span>
        <input type="number" id="seqMin" value="5" min="1" max="180" aria-label="Minutes per zone"
          style="width:62px;background:var(--surface2);border:1px solid var(--border);color:var(--text);border-radius:6px;padding:6px 8px;font-family:var(--mono);font-size:.75rem;outline:none;text-align:center">
        <span class="tlbl">min each</span>
        <button class="btn primary" onclick="runSequence()">Run All</button>
      </div>
      <div id="seqBusy" style="display:flex;gap:10px;align-items:center;flex-wrap:wrap" hidden>
        <span id="seqText" style="font-size:.85rem"></span>
        <button class="btn" onclick="skipNext()">Skip to next</button>
      </div>
    </div>
    <p class="stitle">Groups</p>
    <div class="card" style="margin-bottom:28px">
      <div id="groupList"></div>
      <div id="groupEdit" hidden>
        <div class="fgrid" style="margin-bottom:0">
          <div class="ff"><label for="gName">Group name</label><input type="text" id="gName" maxlength="24" placeholder="e.g. Front yard"></div>
          <div class="ff"><label for="gMode">Run its zones</label><select id="gMode"><option value="0">One after another</option><option value="1">All together</option></select></div>
          <div class="ff"><label for="gMin">Minutes for each zone</label><input type="number" id="gMin" min="1" max="180" value="10"></div>
        </div>
        <div class="ff"><label>Zones</label><div class="dsel" id="gZones"></div></div>
        <div class="brow">
          <button class="btn primary" onclick="saveGroup()">Save group</button>
          <button class="btn" onclick="closeGroup()">Cancel</button>
          <button class="btn danger" id="gDel" onclick="sure(this, deleteGroup)">Delete</button>
        </div>
      </div>
      <button class="btn" id="gNew" onclick="editGroup(-1)">New group</button>
    </div>
    <p class="stitle">Zone Control</p>
    <div class="cgrid" id="zoneCards">
      <div class="zcard">
        <div style="color:var(--muted);font-family:var(--mono);font-size:.75rem">Connecting...</div>
      </div>
    </div>
  </div>
</div>

<!-- ══════════════════ WEATHER ══════════════════ -->
<div class="panel" id="panel-weather">
  <p class="stitle">Current Conditions</p>
  <div class="wcrd">
    <div style="flex:1">
      <div class="wtemp" id="wTemp">--</div>
      <div class="wdesc" id="wDesc">Loading...</div>
      <div class="wrow">
        <div class="wlbl">Rain &nbsp;<span id="wRain">--</span></div>
        <div class="wlbl">Humidity &nbsp;<span id="wHumid">--</span></div>
        <div class="wlbl">Rain skip &nbsp;<span id="wSkip">--</span></div>
        <div class="wlbl">Device IP &nbsp;<span id="wIP">--</span></div>
      </div>
    </div>
  </div>
  <div class="card" style="display:flex;gap:12px;align-items:center;flex-wrap:wrap">
    <p style="font-size:.85rem;flex:1;color:var(--muted)">
      Firmware v<span id="fwVerW">--</span> &nbsp;|&nbsp; Weather refreshes every 10 minutes.
    </p>
    <button class="btn" onclick="forceWeather()">Refresh Now</button>
  </div>
</div>

<!-- ══════════════════ SCHEDULES ══════════════════ -->
<div class="panel" id="panel-schedules">
  <p class="stitle">Active Schedules</p>
  <p class="hint" id="seaNote" style="margin:-6px 0 14px" hidden></p>
  <div class="card stbl-wrap">
    <table class="stbl">
      <thead>
        <tr><th>Zone or group</th><th>Time</th><th>Duration</th><th>Days</th><th>On</th><th></th></tr>
      </thead>
      <tbody id="schedTbody">
        <tr><td colspan="6" style="color:var(--muted);text-align:center;padding:24px">No schedules yet</td></tr>
      </tbody>
    </table>
  </div>
  <div class="sched-cards" id="schedCards"></div>

  <p class="stitle" id="schTitle">Add Schedule</p>
  <div class="card" id="schForm">
    <div class="fgrid">
      <div class="ff">
        <label for="nZone">Zone or group</label>
        <select id="nZone">
        </select>
      </div>
      <div class="ff"><label>Start Time</label><input type="time" id="nTime" value="06:00"></div>
      <div class="ff"><label for="nDur" id="nDurLbl">Duration (min)</label><input type="number" id="nDur" value="10" min="1" max="180"></div>
    </div>
    <div class="ff">
      <label>Days</label>
      <div class="dsel" id="dayToggles">
        <button class="dtog sel" data-d="0">Su</button>
        <button class="dtog sel" data-d="1">Mo</button>
        <button class="dtog sel" data-d="2">Tu</button>
        <button class="dtog sel" data-d="3">We</button>
        <button class="dtog sel" data-d="4">Th</button>
        <button class="dtog sel" data-d="5">Fr</button>
        <button class="dtog sel" data-d="6">Sa</button>
      </div>
    </div>
    <div class="brow">
      <button class="btn primary" id="schSave" onclick="saveSchedule()">Add Schedule</button>
      <button class="btn" id="schCancel" onclick="resetSchedForm()" hidden>Cancel</button>
    </div>
  </div>

  <p class="stitle" style="margin-top:28px">Seasonal Adjustment</p>
  <div class="card">
    <div class="ff"><label for="seaMode">Scheduled runs</label>
      <select id="seaMode" onchange="syncSeason()"><option value="0">Same all year</option><option value="1">Set each month</option></select></div>
    <div class="ff" id="seaOne"><label for="seaAll">Percent of the set duration</label><input type="number" id="seaAll" min="0" max="200" step="5" value="100"></div>
    <div class="months" id="seaMonths" hidden></div>
    <div class="brow"><button class="btn primary" onclick="saveSeason()">Save</button></div>
    <p class="hint">At 50%, a 10 minute schedule waters for 5. At 0%, schedules pause for that month. Runs you start yourself are not changed.</p>
  </div>
</div>

<!-- ══════════════════ OUTPUTS ══════════════════ -->
<div class="panel" id="panel-outputs">
  <div class="note err" id="hwProblem" hidden></div>

  <p class="stitle">Board</p>
  <div class="card">
    <div class="chipname" id="hwChip">--</div>
    <div class="chipinfo" id="hwInfo">Reading board...</div>
    <div class="ff" style="margin-bottom:0">
      <label for="hwPreset">Board layout</label>
      <select id="hwPreset" onchange="loadPreset(this.value)"></select>
    </div>
    <p class="hint">Only layouts for this chip are listed. Picking one fills in everything below; the board keeps its current setup until you save.</p>
  </div>

  <p class="stitle">Pins</p>
  <div class="card">
    <div class="pinmap" id="pinMap"></div>
    <div class="legend">
      <span><i></i>Free</span><span><i class="lz"></i>Zone</span><span><i class="lb"></i>Bus</span><span><i class="li"></i>Input</span>
    </div>
    <p class="hint" id="pinHint" aria-live="polite">Tap a free pin to add it as the next zone.</p>
    <p class="hint" id="pinNote"></p>
  </div>

  <p class="stitle" id="outTitle">Zones</p>
  <div class="card">
    <div id="outRows"></div>
    <div class="addx" id="outTools" style="margin-top:14px">
      <button class="btn" onclick="setAllPolarity(true)">All ON = LOW</button>
      <button class="btn" onclick="setAllPolarity(false)">All ON = HIGH</button>
      <button class="btn danger" onclick="dropLast()">Remove last zone</button>
    </div>
    <p class="hint">Most relay modules switch ON when the pin is LOW. If a relay clicks the wrong way round, flip it here. To retire a zone without renumbering the others, set it to Not used.</p>
  </div>

  <p class="stitle">More</p>
  <details class="acc"><summary>Expanders and I²C <span id="sumExp"></span></summary><div class="accb">
    <div class="addx">
      <select id="xDrv" aria-label="Expander type" onchange="syncExpander()"></select>
      <select id="xAddr" aria-label="Expander address"></select>
      <button class="btn primary" id="xAdd" onclick="addExpander()">Add 8 zones</button>
    </div>
    <p class="hint">Out of pins? An expander chip adds 8 or 16 zones over two wires (I²C), or 8 at a time on a 74HC595 chain.</p>
    <div class="fgrid" id="srBox" style="margin:16px 0 0" hidden>
      <div class="ff"><label for="sr0">Data pin</label><select id="sr0" onchange="setSr(0,this.value)"></select></div>
      <div class="ff"><label for="sr1">Clock pin</label><select id="sr1" onchange="setSr(1,this.value)"></select></div>
      <div class="ff"><label for="sr2">Latch pin</label><select id="sr2" onchange="setSr(2,this.value)"></select></div>
      <div class="ff"><label for="sr3">Enable pin (optional)</label><select id="sr3" onchange="setSr(3,this.value)"></select></div>
    </div>
    <div class="fgrid" style="margin:16px 0 0">
      <div class="ff"><label for="busSda">I²C SDA pin</label><select id="busSda" onchange="setBus('sda',this.value)"></select></div>
      <div class="ff"><label for="busScl">I²C SCL pin</label><select id="busScl" onchange="setBus('scl',this.value)"></select></div>
      <div class="ff"><label for="busOled">OLED address</label><select id="busOled" onchange="setBus('oledAddr',this.value)">
        <option value="60">0x3C (usual)</option><option value="61">0x3D</option></select></div>
    </div>
    <button class="btn" onclick="scanBus()">Scan I²C</button>
    <div class="found" id="busFound" aria-live="polite"></div>
  </div></details>

  <details class="acc"><summary>Master valve or pump <span id="sumMaster"></span></summary><div class="accb">
    <div class="ff"><label for="mOut">Output</label><select id="mOut" onchange="setMaster(+this.value)"></select></div>
    <div class="fgrid" id="mDelays" style="margin-bottom:0">
      <div class="ff"><label for="mOn">Turn on after a zone opens (sec)</label><input type="number" id="mOn" min="0" max="60" oninput="setDelay('masterOn',this.value)"></div>
      <div class="ff"><label for="mOff">Stay on after the last closes (sec)</label><input type="number" id="mOff" min="0" max="60" oninput="setDelay('masterOff',this.value)"></div>
    </div>
    <p class="hint">Runs whenever a zone is on, and is no longer a zone itself. A zone can opt out under its Options.</p>
  </div></details>

  <details class="acc"><summary>Rain sensor and buttons <span id="sumIn"></span></summary><div class="accb">
    <div id="inRows"></div>
    <div class="brow"><button class="btn" id="inAdd" onclick="addInput()">Add input</button></div>
    <p class="hint">Wire each contact between the pin and GND. Most rain sensors open when wet. Rain skips schedules and stops scheduled watering; runs you started keep going.</p>
  </div></details>

  <div class="savebar" id="hwBar" hidden>
    <p id="hwBarMsg">Changes not saved</p>
    <button class="btn" id="hwDiscard" onclick="discardBoard()">Discard</button>
    <button class="btn primary" id="hwSave" onclick="saveBoard()">Save &amp; Reboot</button>
  </div>
</div>

<!-- ══════════════════ SETTINGS ══════════════════ -->
<div class="panel" id="panel-settings">

  <p class="stitle">Settings</p>

  <details class="acc" open><summary>Limits and failsafe <span id="sumLim"></span></summary><div class="accb">
    <div class="fgrid" style="margin-bottom:0">
      <div class="ff"><label for="oMaxOn">Zones on at once (0 = no limit)</label><input type="number" id="oMaxOn" min="0" max="32"></div>
      <div class="ff"><label for="oMaxRun">Longest run in minutes (0 = no limit)</label><input type="number" id="oMaxRun" min="0" max="1440"></div>
    </div>
    <button class="btn primary" onclick="saveLimits()">Save</button>
    <p class="hint">Zones over the limit wait their turn. Set it to what your transformer can power; the master valve is not counted. The longest run switches off any zone left on, however it was started.</p>
  </div></details>

  <details class="acc"><summary>Timezone <span id="sumTz"></span></summary><div class="accb">
    <div class="ff"><label for="cfgTz">Timezone</label>
      <select id="cfgTz" onchange="syncTzForm()"></select></div>
    <div class="ff" id="tzFixed" hidden><label for="cfgTzOff">Hours from UTC</label>
      <input type="number" id="cfgTzOff" min="-12" max="14" value="-8"></div>
    <button class="btn primary" onclick="saveTz()">Save</button>
    <p class="hint">Controller clock: <span id="devTime">not set yet</span>. Named zones follow daylight saving on their own.</p>
  </div></details>

  <details class="acc"><summary>Weather <span id="sumWx"></span></summary><div class="accb">
    <div class="ff"><label for="cfgApi">OpenWeatherMap API key</label>
      <input type="text" id="cfgApi" placeholder="Free key from openweathermap.org" autocomplete="off"></div>
    <div class="city-grid" style="display:grid;grid-template-columns:1fr 1fr;gap:12px">
      <div class="ff"><label for="cfgCity">City</label>
        <input type="text" id="cfgCity" placeholder="e.g. Hollister"></div>
      <div class="ff"><label for="cfgCountry">Country code</label>
        <input type="text" id="cfgCountry" placeholder="e.g. US"></div>
    </div>
    <button class="btn primary" onclick="saveWeather()">Save</button>
    <div style="display:flex;align-items:center;gap:14px;margin-top:18px">
      <span class="ulbl" id="lblMetric">°C / mm</span>
      <label class="sw">
        <input type="checkbox" id="unitToggle" onchange="onUnitToggle()" aria-label="Imperial units">
        <span class="swslide"></span>
      </label>
      <span class="ulbl" id="lblImperial">°F / in</span>
    </div>
  </div></details>

  <details class="acc"><summary>Home Assistant and MQTT <span id="sumMq"></span></summary><div class="accb">
    <label class="chk"><input type="checkbox" id="mqOn"> Connect to an MQTT broker</label>
    <div class="fgrid" style="margin-bottom:0">
      <div class="ff"><label for="mqHost">Broker address</label><input type="text" id="mqHost" placeholder="e.g. 192.168.1.10" autocapitalize="off" autocomplete="off"></div>
      <div class="ff"><label for="mqPort">Port</label><input type="number" id="mqPort" value="1883" min="1" max="65535"></div>
      <div class="ff"><label for="mqUser">User (optional)</label><input type="text" id="mqUser" autocapitalize="off" autocomplete="off"></div>
      <div class="ff"><label for="mqPass">Password (optional)</label><input type="password" id="mqPass" autocomplete="off"></div>
    </div>
    <label class="chk"><input type="checkbox" id="mqHa" checked> Add zones and groups to Home Assistant automatically</label>
    <button class="btn primary" onclick="saveMqtt()">Save</button>
    <p class="hint">Topics start with <span id="mqId" style="font-family:var(--mono)"></span></p>
  </div></details>

  <details class="acc"><summary>Wi-Fi and name <span id="sumNet"></span></summary><div class="accb">
    <div class="ff"><label for="cfgSsid">Wi-Fi network</label>
      <input type="text" id="cfgSsid" placeholder="Network name" autocapitalize="off"></div>
    <div class="ff"><label for="cfgPass">Wi-Fi password</label>
      <input type="password" id="cfgPass" placeholder="Leave blank to keep current" autocomplete="off"></div>
    <div class="ff"><label for="cfgHost">Device name</label>
      <input type="text" id="cfgHost" maxlength="24" autocapitalize="off"></div>
    <button class="btn primary" onclick="saveNetSettings()">Save &amp; Reboot</button>
    <p class="hint">Also answers at http://<span id="hostEx">hydrasprink</span>.local, so a new IP address won't lose it.</p>
  </div></details>

  <details class="acc"><summary>PIN <span id="sumPin"></span></summary><div class="accb">
    <div class="ff" id="pinOldBox" hidden><label for="pinOld">Current PIN</label><input type="password" id="pinOld" inputmode="numeric" autocomplete="off"></div>
    <div class="ff"><label for="pinNew">New PIN (4 or more digits)</label><input type="password" id="pinNew" inputmode="numeric" autocomplete="new-password"></div>
    <div class="brow" style="margin-top:0">
      <button class="btn primary" onclick="savePin(false)">Save PIN</button>
      <button class="btn danger" id="pinDel" onclick="savePin(true)" hidden>Remove PIN</button>
    </div>
    <p class="hint">Asked once on each phone or computer. Traffic on your network isn't encrypted, so pick a PIN you don't use elsewhere. If you forget it, type resetpin in the Serial Monitor.</p>
  </div></details>

  <details class="acc"><summary>Phone app and "Not secure" <span></span></summary><div class="accb">
    <p class="hint" style="margin-top:0"><b>iPhone:</b> in Safari, tap Share, then Add to Home Screen. It opens full screen like an app, with no address bar.</p>
    <p class="hint"><b>Android:</b> in Chrome, open the menu, then Add to Home screen.</p>
    <p class="hint">Browsers call every http:// page "not secure". HTTPS needs a certificate, and those are only issued for public web addresses, not for a device on your own network. If a full warning page appears, choose Continue, and type http:// in front of the address next time.</p>
  </div></details>

  <details class="acc"><summary>OLED display <span id="sumOled"></span></summary><div class="accb">
    <div class="ff">
      <label for="cfgOled">Display type</label>
      <select id="cfgOled">
        <option value="0">None</option>
        <option value="1">Mini 0.91" (128×32)</option>
        <option value="2">Standard 0.96" (128×64)</option>
      </select>
    </div>
    <button class="btn primary" onclick="saveOledSetting()">Save &amp; Reboot</button>
    <p class="hint">Wiring: <span id="oledPins">--</span>. If it stays blank, change its address in the Outputs tab.</p>
  </div></details>

  <details class="acc"><summary>Backup and restore <span></span></summary><div class="accb">
    <div class="brow" style="margin-top:0">
      <a class="btn" id="bkGet" href="/api/backup" download="hydrasprink-backup.json">Download backup</a>
      <button class="btn" onclick="$('bkFile').click()">Restore from file</button>
      <input type="file" id="bkFile" accept=".json,application/json" onchange="pickBackup(this)" hidden>
    </div>
    <div id="bkAsk" hidden>
      <p class="note" style="margin:14px 0 0">Restore <b id="bkName"></b>? This replaces outputs, zones, groups, schedules and settings, then reboots.</p>
      <div class="brow"><button class="btn primary" onclick="restoreBackup()">Restore &amp; Reboot</button><button class="btn" onclick="$('bkAsk').hidden=true">Cancel</button></div>
    </div>
    <p class="hint">Passwords, the PIN and the weather key are left out of the file.</p>
  </div></details>
</div>

<!-- ══════════════════ FIRMWARE ══════════════════ -->
<div class="panel" id="panel-ota">
  <p class="stitle">Firmware Update</p>
  <div class="card" style="display:flex;gap:24px;flex-wrap:wrap;margin-bottom:20px">
    <div>
      <div style="font-family:var(--mono);font-size:.6rem;color:var(--muted);letter-spacing:.1em;text-transform:uppercase">Current Version</div>
      <div style="font-family:var(--mono);font-size:1.1rem;color:var(--accent);margin-top:4px" id="fwVer">--</div>
    </div>
    <div>
      <div style="font-family:var(--mono);font-size:.6rem;color:var(--muted);letter-spacing:.1em;text-transform:uppercase">Chip</div>
      <div style="font-family:var(--mono);font-size:1.1rem;color:var(--accent);margin-top:4px" id="fwChip">--</div>
    </div>
  </div>
  <div class="otadrop" onclick="document.getElementById('otaFile').click()">
    <label style="display:flex;flex-direction:column;align-items:center;gap:12px;cursor:pointer">
      <span style="font-size:2.5rem;color:var(--muted)">&#8679;</span>
      <span style="font-weight:700;font-size:1rem">Upload Firmware</span>
      <span style="font-size:.8rem;color:var(--muted)">Select a .bin compiled for this chip. All zones stop during the update.</span>
      <button class="btn primary" style="pointer-events:none">Choose .bin File</button>
    </label>
    <input type="file" id="otaFile" accept=".bin" onchange="startOTA(this)">
    <div class="pbar" id="pbar"><div class="pfill" id="pfill"></div></div>
    <div class="otamsg" id="otaMsg"></div>
  </div>
</div>

<div class="toast" id="toast"></div>

<script>
function $(id) { return document.getElementById(id); }
var DAYS = ['Su','Mo','Tu','We','Th','Fr','Sa'];
var MONTHS = ['Jan','Feb','Mar','Apr','May','Jun','Jul','Aug','Sep','Oct','Nov','Dec'];
// Limits, seasonal, groups and per-zone options, read again when the device says they changed
var opt = null, optRev = -1;

// Holds raw metric weather from last poll; never mutated
var currentWeather = null;
// Holds latest zones array for sequence runs
var currentZones = [];
// Display preference — synced from device on first poll
var unitIsImperial = false;
// Guard: ignore the programmatic toggle.checked = x during init
var unitReady = false;

// ── Tab switching ──────────────────────────────
function showTab(n) {
  document.querySelectorAll('.panel').forEach(function(p){ p.classList.remove('active'); });
  document.querySelectorAll('.tab').forEach(function(t){ t.classList.remove('active'); });
  document.getElementById('panel-'+n).classList.add('active');
  document.getElementById('tab-'+n).classList.add('active');
  if (n === 'outputs' && !hwDirty()) loadBoard();
}

// Second tap confirms, so a stray thumb can't delete anything
function sure(btn, fn) {
  if (btn.dataset.sure) { btn.dataset.sure = ''; return fn(); }
  var was = btn.innerHTML;
  btn.dataset.sure = 1; btn.textContent = 'Sure?';
  setTimeout(function(){ if (btn.dataset.sure) { btn.dataset.sure = ''; btn.innerHTML = was; } }, 3000);
}

// ── Toast ─────────────────────────────────────
function showToast(msg, isErr) {
  var el = document.getElementById('toast');
  el.textContent = msg;
  el.className = 'toast show' + (isErr ? ' err' : '');
  setTimeout(function(){ el.classList.remove('show'); }, 3000);
}

// ── Clock ─────────────────────────────────────
function tickClock() {
  var n = new Date();
  document.getElementById('htime').textContent = n.toTimeString().slice(0,8);
  document.getElementById('hdate').textContent = n.toDateString();
}
setInterval(tickClock, 1000);
tickClock();

// ── Fetch helper ──────────────────────────────
function apiFetch(path, opts) {
  return fetch(path, opts||{}).then(function(r){
    if(r.status === 401) { showLock(); throw new Error('Enter the PIN'); }
    if(!r.ok) return r.text().then(function(t){ throw new Error(t || 'HTTP '+r.status); });
    return r.json().catch(function(){ return {}; });
  });
}

function post(path, body) {
  return apiFetch(path, {method:'POST', headers:{'Content-Type':'application/json'}, body: JSON.stringify(body)});
}
function fail(e) { showToast(e.message, true); }

// ── PIN screen ────────────────────────────────
function showLock() {
  if (!$('lock').hidden) return;
  $('lock').hidden = false;
  $('lockPin').value = '';
  $('lockPin').focus();
}
function unlock() {
  fetch('/api/login', {method:'POST', headers:{'Content-Type':'application/json'}, body: JSON.stringify({pin: $('lockPin').value})})
    .then(function(r){ return r.ok ? '' : r.text(); })
    .then(function(msg){
      $('lockMsg').textContent = msg;
      if (msg) { $('lockPin').select(); return; }
      $('lock').hidden = true;
      loadSettingsForm(); refresh();
      if ($('panel-outputs').classList.contains('active')) loadBoard();
    }).catch(function(){ $('lockMsg').textContent = 'No answer from the controller'; });
  return false;
}

// ── HTML escape ───────────────────────────────
function esc(s) {
  return String(s).replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;').replace(/"/g,'&quot;');
}

// ══════════════════════════════════════════════
//  UNIT TOGGLE
//  currentWeather always holds °C / mm.
//  renderWeather() converts for display.
//  Saving to device never triggers a reboot.
// ══════════════════════════════════════════════
function onUnitToggle() {
  if (!unitReady) return;
  unitIsImperial = document.getElementById('unitToggle').checked;
  syncUnitLabels();
  renderWeather();
  apiFetch('/api/settings', {
    method: 'POST',
    headers: {'Content-Type':'application/json'},
    body: JSON.stringify({imperial: unitIsImperial})
  })
  .then(function(){ showToast(unitIsImperial ? 'Imperial units' : 'Metric units'); })
  .catch(function(){ showToast('Could not save unit preference', true); });
}

function syncUnitLabels() {
  var m = document.getElementById('lblMetric');
  var i = document.getElementById('lblImperial');
  if(m) m.style.color = unitIsImperial ? 'var(--muted)' : 'var(--accent)';
  if(i) i.style.color = unitIsImperial ? 'var(--accent)' : 'var(--muted)';
}

// ── Weather render ─────────────────────────────
function renderWeather() {
  if (!currentWeather) return;
  var w = currentWeather;
  document.getElementById('wDesc').textContent  = w.description || '--';
  document.getElementById('wHumid').textContent = (w.humidity||0).toFixed(0) + '%';
  if (unitIsImperial) {
    document.getElementById('wTemp').textContent = ((w.tempC||0)*9/5+32).toFixed(1) + ' F';
    document.getElementById('wRain').textContent = ((w.rainMm||0)/25.4).toFixed(2) + ' in';
  } else {
    document.getElementById('wTemp').textContent = (w.tempC||0).toFixed(1) + ' C';
    document.getElementById('wRain').textContent = (w.rainMm||0).toFixed(1) + ' mm';
  }
}

function forceWeather() {
  showToast('Refreshing weather...');
  apiFetch('/api/weather', {method:'POST'})
    .then(function(){ showToast('Weather updated'); refresh(); })
    .catch(function(e){ showToast(e.message, true); });
}

// ── Zone cards ─────────────────────────────────
// Builds the cards on first render; subsequent calls patch in place so that
// inputs the user is editing (zone name, timer minutes) keep focus and value.
// Cards are keyed by zone number; slots set to "Not used" get no card.
var zoneKey = null;
function dur(s) {
  var h = Math.floor(s/3600), m = Math.floor(s%3600/60);
  return h ? h + 'h ' + m + 'm' : m ? m + 'm ' + s%60 + 's' : s + 's';
}
function zoneStateText(z, i) {
  if (z.active) return z.manualOn ? (z.timerRemaining ? 'On, stops in ' + dur(z.timerRemaining) : 'On until you stop it') : dur(z.timerRemaining) + ' remaining';
  if (!z.waiting) return '';
  var q = queue.filter(function(q){ return q.zone === i; })[0];
  return q && q.soak ? 'Soaking, waters again in ' + dur(q.soak) : 'Waiting its turn';
}
var queue = [];
function zoneOptText(i) {
  var o = opt && opt.zone[i];
  return o && o.cycle ? ' · ' + o.cycle + ' min on, ' + o.soak + ' min soak' : '';
}
function buildZoneCards(arr) {
  currentZones = arr;
  var c = document.getElementById('zoneCards');
  var list = [];
  for (var k = 0; k < arr.length; k++) if (arr[k].used) list.push(k);

  document.getElementById('setupCard').hidden = list.length > 0;
  document.getElementById('zoneArea').hidden  = list.length === 0;

  var key = list.join();
  if (key !== zoneKey) {
    zoneKey = key;
    c.innerHTML = list.map(function(i){
      return '<div class="zcard" id="zc' + i + '">' +
        '<div class="zhdr">' +
          '<input class="zname-input" type="text" maxlength="32" value="' + esc(arr[i].name) + '" ' +
            'id="zn' + i + '" aria-label="Zone ' + (i+1) + ' name" ' +
            'oninput="markNameDirty(' + i + ')" ' +
            'onkeydown="if(event.key===\'Enter\')saveName(' + i + ')">' +
          '<button class="btn zname-save" id="zns' + i + '" onclick="saveName(' + i + ')">Save</button>' +
          '<div style="display:flex;align-items:center">' +
            '<div class="dot"></div><span class="znum">Z' + (i+1) + '</span>' +
          '</div>' +
        '</div>' +
        '<div class="zout"></div>' +
        '<div class="zctl">' +
          '<button class="btn zman" onclick="toggleManual(' + i + ')">Manual ON</button>' +
          '<div class="trow">' +
            '<input type="number" id="tm' + i + '" value="10" min="1" max="180" aria-label="Minutes">' +
            '<span class="tlbl">min</span>' +
            '<button class="btn" onclick="timerRun(' + i + ')">Timed Run</button>' +
          '</div>' +
        '</div>' +
        '<div class="cdown"></div>' +
        '<button class="zmore" aria-expanded="false" onclick="toggleZoneOpt(' + i + ',this)">Options</button>' +
        '<div class="zopt" id="zo' + i + '" hidden></div>' +
      '</div>';
    }).join('');
  }

  // Patch in place — never touch focused inputs or the timer-minutes field
  list.forEach(function(i){
    var z = arr[i], card = document.getElementById('zc' + i);
    card.classList.toggle('on', z.active);
    card.querySelector('.dot').classList.toggle('on', z.active);

    var btn = card.querySelector('.zman');
    setText(btn, z.active ? 'Stop' : z.waiting ? 'Cancel' : 'Manual ON');
    btn.classList.toggle('danger', z.active || z.waiting);
    setText(card.querySelector('.cdown'), zoneStateText(z, i));

    var out = card.querySelector('.zout');
    setText(out, z.online ? z.out + zoneOptText(i) : z.out + ' is not answering');
    out.classList.toggle('bad', !z.online);

    // Only sync name from device when the user isn't editing it
    // and hasn't typed an unsaved change
    var nameEl = document.getElementById('zn' + i);
    if (document.activeElement !== nameEl && !nameDirty[i] && nameEl.value !== z.name) nameEl.value = z.name;
  });
}
function setText(el, t) { if (el && el.textContent !== t) el.textContent = t; }

// Tracks zone-name inputs with unsaved edits — keyed by zone index.
// Periodic refresh skips updating any input flagged dirty here.
var nameDirty = {};

function markNameDirty(i) {
  nameDirty[i] = true;
  var btn = document.getElementById('zns' + i);
  if (btn) btn.classList.add('dirty');
}

// Cycle and soak, and the master valve opt-out
function toggleZoneOpt(i, btn) {
  var box = $('zo' + i), o = opt ? opt.zone[i] : null;
  if (!box.hidden || !o) { box.hidden = true; btn.setAttribute('aria-expanded', false); return; }
  box.innerHTML =
    '<div class="trow"><label for="zc' + i + 'c">Water</label><input type="number" id="zc' + i + 'c" min="0" max="180" value="' + o.cycle + '"><span class="tlbl">min, then</span>' +
    '<label for="zc' + i + 's">soak</label><input type="number" id="zc' + i + 's" min="0" max="240" value="' + o.soak + '"><span class="tlbl">min</span></div>' +
    (opt.master >= 0 ? '<label class="chk"><input type="checkbox" id="zc' + i + 'm"' + (o.noMaster ? '' : ' checked') + '> Uses the master valve or pump</label>' : '') +
    '<button class="btn primary" onclick="saveZoneOpt(' + i + ')">Save</button>' +
    '<p class="hint">Splits schedules and groups into short cycles so water soaks in instead of running off. 0 = one long run.</p>';
  box.hidden = false;
  btn.setAttribute('aria-expanded', true);
}
function saveZoneOpt(i) {
  var m = $('zc' + i + 'm');
  post('/api/options', {id:i, cycle:+$('zc'+i+'c').value, soak:+$('zc'+i+'s').value, noMaster: m ? !m.checked : opt.zone[i].noMaster})
    .then(function(){ $('zo'+i).hidden = true; showToast('Options saved'); refresh(); }).catch(fail);
}

function toggleManual(i) {
  var z = currentZones[i], on = z && (z.active || z.waiting);
  post('/api/zone', {zone:i, action: on ? 'stop' : 'manual'}).then(function(r){
    showToast(on ? zoneLabel(i) + ' stopped' : r.waiting ? zoneLabel(i) + ' will start when a zone finishes' : zoneLabel(i) + ' is on');
    refresh();
  }).catch(fail);
}
function timerRun(i) {
  var min = parseInt(document.getElementById('tm'+i).value) || 10;
  post('/api/zone', {zone:i, action:'timer', minutes:min}).then(function(r){
    showToast(r.waiting ? zoneLabel(i) + ' will start when a zone finishes' : zoneLabel(i) + ': ' + min + ' min'); refresh();
  }).catch(fail);
}

function saveName(i) {
  var el = document.getElementById('zn'+i);
  var name = el ? el.value.trim() : 'Zone '+(i+1);
  if (!name) { name = 'Zone '+(i+1); if (el) el.value = name; }
  apiFetch('/api/zone', {
    method:'POST', headers:{'Content-Type':'application/json'},
    body: JSON.stringify({zone:i, action:'rename', name:name})
  }).then(function(){
    showToast('Name saved');
    nameDirty[i] = false;
    var btn = document.getElementById('zns'+i);
    if (btn) btn.classList.remove('dirty');
    if (el) el.blur();
  }).catch(function(){ showToast('Save failed', true); });
}

function stopAll() {
  apiFetch('/api/zone', {
    method:'POST', headers:{'Content-Type':'application/json'},
    body: JSON.stringify({zone:-1, action:'stopall'})
  }).then(function(){ showToast('All zones stopped'); refresh(); })
    .catch(function(e){ showToast('Error: '+e.message, true); });
}

// The controller runs the sequence itself, so this page can be closed
function runSequence() {
  var min = parseInt(document.getElementById('seqMin').value) || 5;
  apiFetch('/api/zone', {
    method:'POST', headers:{'Content-Type':'application/json'},
    body: JSON.stringify({action:'sequence', minutes:min})
  }).then(function(){ showToast('Sequence started, '+min+' min each'); refresh(); })
    .catch(function(e){ showToast('Error: '+e.message, true); });
}
function skipNext() {
  post('/api/zone', {action:'skip'}).then(refresh).catch(fail);
}
// What is lined up after the zones that are on now
function renderQueue(d) {
  queue = d.queue || [];
  $('seqIdle').hidden = d.queued > 0;
  $('seqBusy').hidden = !d.queued;
  var names = [];
  queue.forEach(function(q){ var n = zoneLabel(q.zone); if (names.indexOf(n) < 0) names.push(n); });
  var more = names.length - 3;
  setText($('seqText'), 'Up next: ' + names.slice(0, 3).join(', ') + (more > 0 ? ' and ' + more + ' more' : ''));
}

// ── Groups ─────────────────────────────────────
var editGid = -1, groupKey = '';
function groupZones(g) {
  var a = [];
  currentZones.forEach(function(z, i){ if (z.used && (g.mask >>> i) & 1) a.push(i); });
  return a;
}
function renderGroups() {
  if (!opt) return;
  var rows = opt.groups.map(function(g, i){
    if (!g.used) return '';
    var zs = groupZones(g), busy = zs.some(function(z){ return currentZones[z].active || currentZones[z].waiting; });
    return '<div class="grow' + (busy ? ' on' : '') + '"><div class="gname"><b>' + esc(g.name) + '</b><small>' +
      (zs.length ? zs.map(function(z){ return esc(zoneLabel(z)); }).join(', ') : 'No zones in use') + '<br>' +
      g.minutes + ' min each, ' + (g.together ? 'all together' : 'one after another') + '</small></div>' +
      '<button class="btn" onclick="editGroup(' + i + ')">Edit</button>' +
      '<button class="btn ' + (busy ? 'danger' : 'primary') + '" onclick="runGroup(' + i + ',' + busy + ')">' + (busy ? 'Stop' : 'Run') + '</button></div>';
  }).join('') || '<p class="hint" style="margin:0 0 12px">Put zones in a group to run or schedule them as one.</p>';
  if (rows !== groupKey) { groupKey = rows; $('groupList').innerHTML = rows; }
}
function runGroup(i, busy) {
  post('/api/zone', {action: busy ? 'groupstop' : 'group', group:i})
    .then(function(){ showToast(opt.groups[i].name + (busy ? ' stopped' : ' started')); refresh(); }).catch(fail);
}
function editGroup(i) {
  var g = i >= 0 ? opt.groups[i] : {name:'', mask:0, together:false, minutes:10};
  editGid = i;
  $('gName').value = g.name; $('gMode').value = g.together ? '1' : '0'; $('gMin').value = g.minutes;
  $('gZones').innerHTML = currentZones.map(function(z, k){
    return z.used ? '<button class="gchip' + ((g.mask >>> k) & 1 ? ' sel' : '') + '" data-z="' + k + '" aria-pressed="' + !!((g.mask >>> k) & 1) + '" onclick="this.setAttribute(\'aria-pressed\',this.classList.toggle(\'sel\'))">' + esc(zoneLabel(k)) + '</button>' : ''; }).join('');
  $('gDel').hidden = i < 0;
  $('groupList').hidden = $('gNew').hidden = true;
  $('groupEdit').hidden = false;
}
function closeGroup() { $('groupEdit').hidden = true; $('groupList').hidden = $('gNew').hidden = false; }
function saveGroup() {
  var mask = 0;
  document.querySelectorAll('#gZones .sel').forEach(function(b){ mask += Math.pow(2, +b.dataset.z); });
  var body = {name: $('gName').value.trim(), mask: mask, together: $('gMode').value === '1', minutes: +$('gMin').value || 10};
  if (editGid >= 0) body.id = editGid;
  post('/api/group', body).then(function(){ closeGroup(); showToast('Group saved'); refresh(); }).catch(fail);
}
function deleteGroup() {
  apiFetch('/api/group/' + editGid, {method:'DELETE'}).then(function(){ closeGroup(); showToast('Group deleted'); refresh(); }).catch(fail);
}

// Returns the current display name for zone index z, or a "Zone N" fallback
// if names haven't loaded yet or are empty.
function zoneLabel(z) {
  if (currentZones && currentZones[z] && currentZones[z].name) return currentZones[z].name;
  return 'Zone ' + (z+1);
}

// Schedules can outlive the output they were made for
function schedLabel(s) {
  var bad = ' <span style="color:var(--danger)">(no output)</span>';
  if (s.group !== undefined) {
    var g = opt && opt.groups[s.group];
    return g && g.used ? esc(g.name) + ' <small style="color:#8ea0b8">group</small>' : 'Group ' + (s.group+1) + bad;
  }
  var q = currentZones[s.zone];
  return esc(zoneLabel(s.zone)) + (q && q.used ? '' : bad);
}

// Keeps the zone and group list in the form in step, without losing the selection
function syncZoneSelect() {
  var sel = $('nZone'), html = '';
  var gs = opt ? opt.groups.map(function(g, i){ return g.used ? '<option value="g' + i + '">' + esc(g.name) + '</option>' : ''; }).join('') : '';
  if (gs) html += '<optgroup label="Groups">' + gs + '</optgroup><optgroup label="Zones">';
  currentZones.forEach(function(z, i){ if (z.used) html += '<option value="z' + i + '">' + esc(zoneLabel(i)) + '</option>'; });
  if (sel.dataset.key === html) return;
  var keep = sel.value;
  sel.dataset.key = html;
  sel.innerHTML = html;
  if (keep) sel.value = keep;
  if (sel.selectedIndex < 0) sel.selectedIndex = 0;
}

// ── Schedules ──────────────────────────────────
var schedList = [], schedKey = '', editSid = -1;
function buildSchedules(list) {
  schedList = list || [];
  var pct = opt ? opt.season[new Date().getMonth()] : 100;
  $('seaNote').hidden = pct === 100 || !schedList.length;
  setText($('seaNote'), pct === 0 ? 'Schedules are paused this month (seasonal adjustment 0%).' : 'Running at ' + pct + '% this month.');

  // Redraw only when something changed, so a tap never lands on a moving row
  var html = '', cards = '';
  schedList.forEach(function(s, i){
    var chips = DAYS.map(function(d, k){ return '<span class="dchip' + (s.days & (1<<k) ? ' on' : '') + '">' + d + '</span>'; }).join('');
    var time = String(s.hour).padStart(2,'0') + ':' + String(s.minute).padStart(2,'0');
    var len = (s.durationSec >= 60 ? Math.round(s.durationSec/60) + ' min' : s.durationSec + ' s') + (s.group !== undefined ? ' each' : '');
    var sw = '<label class="sw"><input type="checkbox"' + (s.enabled ? ' checked' : '') + ' aria-label="Schedule on" onchange="toggleSchedule(' + i + ',this.checked)"><span class="swslide"></span></label>';
    var acts = '<button class="btn" onclick="editSchedule(' + i + ')">Edit</button><button class="btn danger" aria-label="Delete schedule" onclick="sure(this,function(){delSchedule(' + i + ')})">&#x2715;</button>';
    var dim = s.enabled ? '' : ' style="opacity:.55"';
    html += '<tr><td' + dim + '>' + schedLabel(s) + '</td><td' + dim + '><span style="font-family:var(--mono)">' + time + '</span></td><td' + dim + '>' + len + '</td><td' + dim + '><div class="dchips">' + chips + '</div></td><td>' + sw + '</td><td><div class="sacts">' + acts + '</div></td></tr>';
    cards += '<div class="card" style="margin-bottom:10px">' +
      '<div style="display:flex;justify-content:space-between;align-items:center;gap:12px"><div' + dim + '><b>' + schedLabel(s) + '</b>' +
      '<div style="font-size:.88rem;color:#8ea0b8;margin-top:3px"><span style="font-family:var(--mono);color:var(--accent2)">' + time + '</span> · ' + len + '</div></div>' + sw + '</div>' +
      '<div class="dchips" style="margin:12px 0"' + dim + '>' + chips + '</div><div class="sacts">' + acts + '</div></div>';
  });
  if (html === schedKey && html) return;
  schedKey = html;
  $('schedTbody').innerHTML = html || '<tr><td colspan="6" style="color:var(--muted);text-align:center;padding:24px">No schedules yet</td></tr>';
  $('schedCards').innerHTML = cards || '<div class="card" style="color:#8ea0b8;text-align:center;padding:24px;font-size:.85rem">No schedules yet</div>';
}

document.querySelectorAll('.dtog').forEach(function(btn){
  btn.addEventListener('click', function(){ btn.classList.toggle('sel'); });
});

function saveSchedule() {
  var t = $('nTime').value.split(':'), who = $('nZone').value, days = 0;
  document.querySelectorAll('#dayToggles .dtog').forEach(function(b, i){ if (b.classList.contains('sel')) days |= 1 << i; });
  if (!days) { showToast('Select at least one day', true); return; }
  if (!who)  { showToast('Set up an output first', true); return; }
  if (t.length < 2) { showToast('Pick a start time', true); return; }
  var body = {hour:+t[0], minute:+t[1], durationSec:(parseInt($('nDur').value) || 10) * 60, days:days};
  body[who[0] === 'g' ? 'group' : 'zone'] = +who.slice(1);
  var edit = editSid >= 0;
  if (edit) body.id = editSid;
  post('/api/schedule', body).then(function(){
    showToast(edit ? 'Schedule updated' : 'Schedule added'); resetSchedForm(); refresh();
  }).catch(fail);
}
function editSchedule(i) {
  var s = schedList[i];
  editSid = i;
  syncZoneSelect();
  $('nZone').value = s.group !== undefined ? 'g' + s.group : 'z' + s.zone;
  $('nTime').value = String(s.hour).padStart(2,'0') + ':' + String(s.minute).padStart(2,'0');
  $('nDur').value = Math.max(1, Math.round(s.durationSec/60));
  document.querySelectorAll('#dayToggles .dtog').forEach(function(b, k){ b.classList.toggle('sel', !!(s.days & (1<<k))); });
  $('schTitle').textContent = 'Edit Schedule';
  $('schSave').textContent = 'Save Changes';
  $('schCancel').hidden = false;
  $('schForm').style.borderColor = 'var(--accent)';
  $('schTitle').scrollIntoView({behavior:'smooth', block:'center'});
}
function resetSchedForm() {
  editSid = -1;
  $('schTitle').textContent = 'Add Schedule';
  $('schSave').textContent = 'Add Schedule';
  $('schCancel').hidden = true;
  $('schForm').style.borderColor = '';
}
function toggleSchedule(i, on) {
  post('/api/schedule', {id:i, enabled:on}).then(function(){ showToast(on ? 'Schedule on' : 'Schedule off'); refresh(); })
    .catch(function(e){ schedKey = ''; fail(e); refresh(); });
}
function delSchedule(i) {
  apiFetch('/api/schedule/' + i, {method:'DELETE'}).then(function(){ resetSchedForm(); showToast('Schedule removed'); refresh(); }).catch(fail);
}

// ── Seasonal adjustment ────────────────────────
function fillSeason() {
  var s = opt.season, same = s.every(function(p){ return p === s[0]; });
  $('seaMode').value = same ? '0' : '1';
  $('seaAll').value = s[0];
  $('seaMonths').innerHTML = MONTHS.map(function(m, i){
    return '<div class="ff"><label for="sea' + i + '">' + m + '</label><input type="number" id="sea' + i + '" min="0" max="200" step="5" value="' + s[i] + '"></div>'; }).join('');
  syncSeason();
}
function syncSeason() { var each = $('seaMode').value === '1'; $('seaOne').hidden = each; $('seaMonths').hidden = !each; }
function saveSeason() {
  var each = $('seaMode').value === '1';
  var s = MONTHS.map(function(_, i){ var v = parseInt($(each ? 'sea' + i : 'seaAll').value); return isNaN(v) ? 100 : v; });
  post('/api/options', {season:s}).then(function(){ showToast('Seasonal adjustment saved'); refresh(); }).catch(fail);
}

// ── Options from the device ────────────────────
function loadOptions(rev) {
  return apiFetch('/api/options').then(function(d){
    opt = d; optRev = rev;
    $('oMaxOn').value = d.maxOn; $('oMaxRun').value = d.maxRun;
    $('sumLim').textContent = (d.maxOn ? d.maxOn + ' at once' : 'No zone limit') + ', ' + (d.maxRun ? dur(d.maxRun*60).replace(/ 0[ms]$/, '') + ' max' : 'no time limit');
    fillSeason(); refresh();
  }).catch(function(){});
}
function saveLimits() {
  post('/api/options', {maxOn:+$('oMaxOn').value || 0, maxRun:+$('oMaxRun').value || 0}).then(function(){ showToast('Limits saved'); refresh(); }).catch(fail);
}

// ── Settings form ──────────────────────────────
function loadSettingsForm() {
  apiFetch('/api/settings').then(function(d){
    $('cfgSsid').value = d.ssid || ''; $('sumNet').textContent = d.ssid || 'Setup mode';
    $('cfgHost').value = d.hostName; $('hostEx').textContent = d.hostName;
    $('cfgApi').value = d.api || ''; $('cfgCity').value = d.city || ''; $('cfgCountry').value = d.country || '';
    $('sumWx').textContent = d.api ? d.city : 'No key yet';
    $('cfgOled').value = String(d.oled); $('sumOled').textContent = ['None','0.91"','0.96"'][d.oled];
    $('oledPins').textContent = d.sda < 0 ? 'no I²C pins set (see Outputs)'
      : 'SDA = GPIO ' + d.sda + ', SCL = GPIO ' + d.scl + ', address ' + hex(d.oledAddr);
    fillTz(d.tzRule || '', d.tzOffset);
    $('sumTz').textContent = d.tzRule ? $('cfgTz').options[$('cfgTz').selectedIndex].text : 'UTC' + (d.tzOffset < 0 ? '' : '+') + d.tzOffset;
    var m = d.mqtt;
    $('mqOn').checked = m.on; $('mqHa').checked = m.ha; $('mqHost').value = m.host; $('mqPort').value = m.port; $('mqUser').value = m.user;
    $('mqPass').value = ''; $('mqPass').placeholder = m.hasPass ? 'Leave blank to keep current' : ''; $('mqId').textContent = m.id;
    $('sumPin').textContent = d.pinSet ? 'On' : 'Off';
    $('pinOldBox').hidden = $('pinDel').hidden = !d.pinSet;
  }).catch(function(){});
}
function saveWeather() {
  post('/api/settings', {api: $('cfgApi').value.trim(), city: $('cfgCity').value.trim(), country: $('cfgCountry').value.trim()})
    .then(function(){ showToast('Weather settings saved'); loadSettingsForm(); setTimeout(refresh, 1500); }).catch(fail);
}
function saveMqtt() {
  post('/api/settings', {mqtt: {on: $('mqOn').checked, ha: $('mqHa').checked, host: $('mqHost').value.trim(), port: +$('mqPort').value || 1883, user: $('mqUser').value.trim(), pass: $('mqPass').value}})
    .then(function(){ showToast('MQTT settings saved'); loadSettingsForm(); setTimeout(refresh, 2000); }).catch(fail);
}
function savePin(remove) {
  var pin = remove ? '' : $('pinNew').value;
  if (!remove && pin.length < 4) { showToast('Use 4 or more digits', true); return; }
  post('/api/pin', {pin: pin, old: $('pinOld').value}).then(function(){
    $('pinOld').value = $('pinNew').value = '';
    showToast(remove ? 'PIN removed' : 'PIN saved. Other devices will be asked for it.'); loadSettingsForm();
  }).catch(fail);
}

// ── Backup ─────────────────────────────────────
var backupText = '';
function pickBackup(input) {
  var f = input.files[0];
  if (!f) return;
  f.text().then(function(t){ backupText = t; $('bkName').textContent = f.name; $('bkAsk').hidden = false; });
  input.value = '';
}
function restoreBackup() {
  apiFetch('/api/restore', {method:'POST', headers:{'Content-Type':'application/json'}, body: backupText}).then(function(r){
    $('bkAsk').hidden = true;
    showToast(r.note || 'Restored. Restarting...');
    waitForBoard(20);
  }).catch(fail);
}

function saveOledSetting() {
  var sel = document.getElementById('cfgOled');
  if (!sel) return;
  apiFetch('/api/settings', {
    method:'POST', headers:{'Content-Type':'application/json'},
    body: JSON.stringify({oled: parseInt(sel.value)})
  }).then(function(){ showToast('OLED saved — rebooting if changed...'); })
    .catch(function(e){ showToast('Error: '+e.message, true); });
}

function saveNetSettings() {
  apiFetch('/api/settings', {
    method:'POST', headers:{'Content-Type':'application/json'},
    body: JSON.stringify({
      ssid:     document.getElementById('cfgSsid').value,
      pass:     document.getElementById('cfgPass').value,
      hostName: document.getElementById('cfgHost').value.trim()
    })
  }).then(function(){ showToast('Saved — rebooting...'); })
    .catch(function(e){ showToast('Error: '+e.message, true); });
}

// ── Timezone ───────────────────────────────────
var TZ_LIST = [
  ['US Pacific','PST8PDT,M3.2.0,M11.1.0'],['US Mountain','MST7MDT,M3.2.0,M11.1.0'],['Arizona','MST7'],
  ['US Central','CST6CDT,M3.2.0,M11.1.0'],['US Eastern','EST5EDT,M3.2.0,M11.1.0'],
  ['Alaska','AKST9AKDT,M3.2.0,M11.1.0'],['Hawaii','HST10'],
  ['UK and Ireland','GMT0BST,M3.5.0/1,M10.5.0'],['Central Europe','CET-1CEST,M3.5.0,M10.5.0/3'],
  ['Eastern Europe','EET-2EEST,M3.5.0/3,M10.5.0/4'],['Sydney, Melbourne','AEST-10AEDT,M10.1.0,M4.1.0/3'],
  ['Brisbane','AEST-10'],['New Zealand','NZST-12NZDT,M9.5.0,M4.1.0/3']
];
function fillTz(rule, off) {
  var sel = document.getElementById('cfgTz'), known = rule === '';
  sel.innerHTML = '<option value="">Fixed offset, no daylight saving</option>' + TZ_LIST.map(function(t){
    if (t[1] === rule) known = true;
    return '<option value="' + t[1] + '">' + t[0] + '</option>';
  }).join('') + (known ? '' : '<option value="' + esc(rule) + '">Custom: ' + esc(rule) + '</option>');
  sel.value = rule;
  document.getElementById('cfgTzOff').value = off;
  syncTzForm();
}
function syncTzForm() { document.getElementById('tzFixed').hidden = document.getElementById('cfgTz').value !== ''; }
function saveTz() {
  apiFetch('/api/settings', {
    method:'POST', headers:{'Content-Type':'application/json'},
    body: JSON.stringify({tzRule: document.getElementById('cfgTz').value,
                          tzOffset: parseInt(document.getElementById('cfgTzOff').value) || 0})
  }).then(function(){ showToast('Timezone saved'); loadSettingsForm(); refresh(); })
    .catch(function(e){ showToast('Error: '+e.message, true); });
}

// ══════════════════════════════════════════════
//  OUTPUTS TAB
//  board = what the device reports, draft = the layout being edited.
//  The device checks every layout again before saving it.
// ══════════════════════════════════════════════
var board = null, draft = null, lastLow = true;
function hex(n) { return '0x' + n.toString(16).toUpperCase(); }
function copy(o) { return JSON.parse(JSON.stringify(o)); }
function plain(l) { var c = copy(l); delete c.edited; return JSON.stringify(c); }
var delays = {masterOn:0, masterOff:0};                 // saved with the layout, but need no reboot
function layoutDirty() { return !!board && plain(draft) !== plain(board.layout); }
function delaysDirty() { return !!opt && (delays.masterOn !== opt.masterOn || delays.masterOff !== opt.masterOff); }
function hwDirty() { return layoutDirty() || (!!board && delaysDirty()); }
function drvInfo(k) { return board.drivers.filter(function(d){ return d.key === k; })[0]; }
// Pins on offer: the free ones, plus any this board has wired itself
function pinsFor(own) { return board.pins.concat(own || []).sort(function(a, b){ return a - b; }); }

function loadBoard() {
  return apiFetch('/api/board').then(function(d){
    board = d; draft = copy(d.layout);
    if (opt) delays = {masterOn:opt.masterOn, masterOff:opt.masterOff};
    $('hwChip').textContent = d.chip;
    $('hwInfo').textContent = d.model + ' · ' + d.flashMB + ' MB flash · ' +
      (d.psramKB ? Math.round(d.psramKB/1024) + ' MB PSRAM' : 'no PSRAM in use');
    $('hwProblem').hidden = !d.problem;
    $('hwProblem').textContent = 'The saved layout can\'t run on this board, so all outputs are off. ' + d.problem + '.';
    $('hwPreset').innerHTML = '<option value=""></option>' +
      d.presets.map(function(p){ return '<option value="' + p.id + '">' + esc(p.name) + '</option>'; }).join('');
    $('xDrv').innerHTML = d.drivers.filter(function(x){ return x.ch; }).map(function(x){
      return '<option value="' + x.key + '">' + x.name + '</option>'; }).join('');
    $('xDrv').value = 'mcp23017';
    syncExpander();
    renderBoard();
  }).catch(function(e){ $('hwInfo').textContent = 'Could not read the board: ' + e.message; });
}
function loadPreset(id) {
  if (!id) return;
  apiFetch('/api/board?preset=' + encodeURIComponent(id)).then(function(l){
    draft = l;
    if (l.outputs.length) lastLow = l.outputs[0].low;
    pinSay('Layout filled in. Check it against your wiring, then save.');
    renderBoard();
  }).catch(function(e){ showToast(e.message, true); });
}
function edited() { draft.edited = true; renderBoard(); }
function pinSay(t) { $('pinHint').textContent = t; }

// One line saying which pins are left out, and why. 6,7,8 -> 6–8
function pinNote(shown) {
  if (board.unlisted) return 'This chip is not in the pin table yet, so check its datasheet before using a pin.';
  var parts = [];
  for (var why in board.hidden) {
    var runs = [];
    board.hidden[why].forEach(function(n){
      if (shown.indexOf(n) >= 0) return;
      var r = runs[runs.length-1];
      if (r && r[1] === n - 1) r[1] = n; else runs.push([n, n]);
    });
    if (runs.length) parts.push(why + ' ' + runs.map(function(r){
      return r[0] === r[1] ? r[0] : r[0] + (r[1] > r[0]+1 ? '–' : ', ') + r[1]; }).join(', '));
  }
  return parts.length ? 'Not shown, because they aren\'t safe to use as outputs: ' + parts.join('; ') + '.' : '';
}

// pin number -> {z: zone index} or {bus: label}
function pinUse() {
  var u = {}, i2c = false, sr = false;
  draft.outputs.forEach(function(o, i){
    if (o.drv === 'gpio') u[o.ch] = {z:i};
    else if (o.drv === 'hc595') sr = true;
    else if (o.drv !== 'none') i2c = true;
  });
  if (i2c || parseInt($('cfgOled').value)) { put(draft.sda,'SDA'); put(draft.scl,'SCL'); }
  if (sr) ['DATA','CLK','LATCH','EN'].forEach(function(n, k){ put(draft.sr[k], n); });
  draft.inputs.forEach(function(q, i){ if (q.act && q.pin >= 0 && !u[q.pin]) u[q.pin] = {inp:i, bus:'IN' + (i+1)}; });
  function put(p, n) { if (p >= 0 && !u[p]) u[p] = {bus:n}; }
  return u;
}

function renderBoard() {
  var use = pinUse(), html = '';
  $('hwPreset').value = draft.preset;
  if ($('hwPreset').selectedIndex < 0) $('hwPreset').value = '';
  var opts = $('hwPreset').options;
  opts[0].text = draft.outputs.length ? 'Custom' : 'Choose your board...';
  board.presets.forEach(function(p, i){ opts[i+1].text = p.name + (p.id === draft.preset && draft.edited && p.count ? ' (edited)' : ''); });

  // A pin the board uses for its own bus shows up while it is in use
  var shown = pinsFor(draft.ownZone.concat(draft.ownBus.filter(function(n){ return use[n]; })));
  shown.forEach(function(n){
    var u = use[n], tag = !u ? 'free' : u.bus || (u.z === draft.master ? 'MASTER' : 'Z' + (u.z+1));
    html += '<button class="pin' + (!u ? '' : u.inp !== undefined ? ' in' : u.bus ? ' bus' : ' zone') + '" onclick="tapPin(' + n + ')" aria-label="GPIO ' + n + ', ' + tag + '">' + n + '<small>' + tag + '</small></button>';
  });
  $('pinMap').innerHTML = html;
  $('pinNote').textContent = pinNote(shown);

  var used = draft.outputs.filter(function(o, i){ return o.drv !== 'none' && i !== draft.master; }).length;
  $('outTitle').textContent = 'Zones (' + used + ' of ' + board.max + ')';
  $('outRows').innerHTML = draft.outputs.length ? draft.outputs.map(rowHtml).join('') :
    '<p class="hint" style="margin:0">No zones yet. Pick a board layout, or tap a free pin above.</p>';
  $('outTools').hidden = !draft.outputs.length;

  // Bus pins
  ['sda','scl'].forEach(function(k){ $(k === 'sda' ? 'busSda' : 'busScl').innerHTML = pinOptions(draft[k], use, true); });
  $('busOled').value = String(draft.oledAddr);
  var hasSr = draft.outputs.some(function(o){ return o.drv === 'hc595'; });
  $('srBox').hidden = !hasSr;
  for (var k = 0; k < 4; k++) $('sr'+k).innerHTML = pinOptions(draft.sr[k], use, true);

  var chips = draft.outputs.some(function(o){ return o.drv !== 'none' && o.drv !== 'gpio'; });
  $('sumExp').textContent = chips ? 'In use' : 'None';

  // Master valve
  var names = function(sel, skip){ return draft.outputs.map(function(o, i){
    return o.drv === 'none' || i === skip ? '' : '<option value="' + i + '"' + (i === sel ? ' selected' : '') + '>Z' + (i+1) + ' ' + esc(zoneLabel(i)) + '</option>'; }).join(''); };
  $('mOut').innerHTML = '<option value="-1">None</option>' + names(draft.master);
  $('sumMaster').textContent = draft.master < 0 ? 'None' : 'Output ' + (draft.master+1);
  $('mDelays').hidden = draft.master < 0;
  if (document.activeElement !== $('mOn'))  $('mOn').value  = delays.masterOn;
  if (document.activeElement !== $('mOff')) $('mOff').value = delays.masterOff;

  // Rain sensor and buttons
  var ACTS = ['Not used','Rain sensor','Stop all','Zone on/off','Run group'], n = 0;
  $('inRows').innerHTML = draft.inputs.map(function(q, i){
    if (!q.act) return '';
    n++;
    var h = '<select aria-label="Input ' + (i+1) + ' does" onchange="setIn(' + i + ',\'act\',+this.value)">' + ACTS.map(function(a, k){ return '<option value="' + k + '"' + (k === q.act ? ' selected' : '') + '>' + a + '</option>'; }).join('') + '</select>';
    if (q.act === 3) h += '<select aria-label="Zone" onchange="setIn(' + i + ',\'arg\',+this.value)">' + names(q.arg, draft.master) + '</select>';
    if (q.act === 4) h += '<select aria-label="Group" onchange="setIn(' + i + ',\'arg\',+this.value)">' + (opt ? opt.groups.map(function(g, k){ return g.used ? '<option value="' + k + '"' + (k === q.arg ? ' selected' : '') + '>' + esc(g.name) + '</option>' : ''; }).join('') : '') + '</select>';
    h += '<select aria-label="Input ' + (i+1) + ' pin" onchange="setIn(' + i + ',\'pin\',+this.value)"><option value="-1">Pick a pin</option>' + board.pins.map(function(p){
      return p !== q.pin && use[p] ? '' : '<option value="' + p + '"' + (p === q.pin ? ' selected' : '') + '>GPIO ' + p + '</option>'; }).join('') + '</select>';
    h += '<select aria-label="Input ' + (i+1) + ' acts when" onchange="setIn(' + i + ',\'open\',this.value===\'1\')"><option value="0">When contact closes</option><option value="1"' + (q.open ? ' selected' : '') + '>When contact opens</option></select>';
    return '<div class="inrow"><b>IN' + (i+1) + '</b><div class="addx">' + h + '</div></div>';
  }).join('');
  $('sumIn').textContent = n ? n + ' set up' : 'None';
  $('inAdd').hidden = n >= draft.inputs.length;

  $('hwBar').hidden = !hwDirty();
  $('hwBar').classList.remove('err');
  $('hwSave').textContent = layoutDirty() ? 'Save & Reboot' : 'Save';
  $('hwBarMsg').textContent = layoutDirty() ? 'Not saved yet. Saving restarts the board and stops running zones.' : 'Not saved yet.';
}

function setMaster(i) { draft.master = i; draft.inputs.forEach(function(q){ if (q.act === 3 && q.arg === i) q.arg = firstZone(); }); edited(); }
function setDelay(k, v) { delays[k] = Math.max(0, Math.min(60, parseInt(v) || 0)); renderBoard(); }
function firstZone() { for (var i = 0; i < draft.outputs.length; i++) if (draft.outputs[i].drv !== 'none' && i !== draft.master) return i; return 0; }
function firstGroup() { var g = opt ? opt.groups : []; for (var i = 0; i < g.length; i++) if (g[i].used) return i; return -1; }
function addInput() {
  var i = 0;
  while (draft.inputs[i].act) i++;
  var rain = !draft.inputs.some(function(q){ return q.act === 1; }), use = pinUse();
  var free = board.pins.filter(function(p){ return !use[p]; });
  draft.inputs[i] = {act: rain ? 1 : 2, pin: free.length ? free[free.length-1] : -1, arg: 0, open: rain};
  edited();
}
function setIn(i, k, v) {
  var q = draft.inputs[i];
  if (k === 'act') {
    if (v === 4 && firstGroup() < 0) { showToast('Make a group first, on the Zones tab', true); return renderBoard(); }
    q.arg = v === 3 ? firstZone() : v === 4 ? firstGroup() : 0;
    if (v === 1) q.open = true; else if (q.act === 1) q.open = false;
    if (!v) { draft.inputs[i] = {act:0, pin:-1, arg:0, open:false}; return edited(); }
  }
  q[k] = v;
  edited();
}

function pinOptions(cur, use, bus) {
  return (bus ? '<option value="-1">Not set</option>' : '') +
    pinsFor(bus ? draft.ownBus : draft.ownZone).map(function(n){
      return n !== cur && use[n] ? '' : '<option value="' + n + '"' + (n === cur ? ' selected' : '') + '>GPIO ' + n + '</option>';
    }).join('');
}
function numOptions(from, to, cur, f) {
  var h = '';
  for (var i = from; i <= to; i++) h += '<option value="' + i + '"' + (i === cur ? ' selected' : '') + '>' + f(i) + '</option>';
  return h;
}
function addrOptions(d, cur) {
  return numOptions(0x20, 0x27, cur, hex) + (d.alt ? numOptions(0x38, 0x3F, cur, hex) : '');
}
function rowHtml(o, i) {
  var d = drvInfo(o.drv), sel = '';
  sel += '<select aria-label="Zone ' + (i+1) + ' type" onchange="setDrv(' + i + ',this.value)">' +
    board.drivers.slice(1).concat(board.drivers[0]).map(function(x){
      return '<option value="' + x.key + '"' + (x.key === o.drv ? ' selected' : '') + '>' + x.name + '</option>'; }).join('') + '</select>';
  if (o.drv === 'gpio') {
    sel += '<select aria-label="Zone ' + (i+1) + ' pin" onchange="setOut(' + i + ',\'ch\',+this.value)">' + pinOptions(o.ch, pinUse()) + '</select>';
  } else if (o.drv !== 'none') {
    if (d.i2c) sel += '<select aria-label="Zone ' + (i+1) + ' address" onchange="setOut(' + i + ',\'addr\',+this.value)">' + addrOptions(d, o.addr) + '</select>';
    sel += '<select aria-label="Zone ' + (i+1) + ' channel" onchange="setOut(' + i + ',\'ch\',+this.value)">' +
      numOptions(0, d.ch - 1, o.ch, function(c){ return (d.i2c ? 'P' : 'Q') + c; }) + '</select>';
  }
  var pol = o.drv === 'none' ? '<span></span>' :
    '<button class="pol" onclick="setOut(' + i + ',\'low\',' + !o.low + ')">ON = ' + (o.low ? 'LOW' : 'HIGH') + '</button>';
  return '<div class="orow" id="or' + i + '">' +
    '<div class="oname"><b>Z' + (i+1) + '</b>' + (o.drv === 'none' ? '' : i === draft.master ? 'Master valve' : esc(zoneLabel(i))) + '</div>' +
    '<div class="osel">' + sel + '</div>' + pol +
    '<button class="btn" onclick="testOut(' + i + ')"' + (o.drv === 'none' ? ' style="visibility:hidden"' : '') + '>Test</button></div>';
}

function tapPin(n) {
  var u = pinUse()[n];
  if (u && u.bus) return pinSay('GPIO ' + n + (u.inp !== undefined ? ' is input ' + (u.inp+1) + '.' : ' is used by the bus (' + u.bus + ').'));
  if (u) {
    var row = $('or' + u.z);
    row.scrollIntoView({behavior:'smooth', block:'center'});
    row.classList.add('flash');
    setTimeout(function(){ row.classList.remove('flash'); }, 1200);
    return;
  }
  if (draft.outputs.length >= board.max) return pinSay('That\'s the limit of ' + board.max + ' zones.');
  draft.outputs.push({drv:'gpio', ch:n, low:lastLow});
  pinSay('GPIO ' + n + ' added as zone ' + draft.outputs.length + '.');
  edited();
}
function firstFree(drv, addr) {
  var d = drvInfo(drv);
  for (var c = 0; c < d.ch; c++) if (!draft.outputs.some(function(o){ return o.drv === drv && o.ch === c && (!d.i2c || o.addr === addr); })) return c;
  return -1;
}
function setDrv(i, k) {
  var low = draft.outputs[i].low !== undefined ? draft.outputs[i].low : lastLow;
  if (k === 'none') { draft.outputs[i] = {drv:'none'}; if (draft.master === i) draft.master = -1; return edited(); }
  draft.outputs[i] = {drv:'none'};                       // free its old spot first
  if (k === 'gpio') {
    var use = pinUse(), free = pinsFor(draft.ownZone).filter(function(n){ return !use[n]; })[0];
    if (free === undefined) { showToast('No free pins left', true); return edited(); }
    draft.outputs[i] = {drv:k, ch:free, low:low};
  } else {
    var d = drvInfo(k), a = 0x20, c = firstFree(k, a);
    while (d.i2c && c < 0 && a < 0x27) c = firstFree(k, ++a);
    if (c < 0) { showToast('No free channels left', true); return edited(); }
    draft.outputs[i] = d.i2c ? {drv:k, addr:a, ch:c, low:low} : {drv:k, ch:c, low:low};
  }
  edited();
}
function setOut(i, k, v) { draft.outputs[i][k] = v; if (k === 'low') lastLow = v; edited(); }
function setAllPolarity(low) { lastLow = low; draft.outputs.forEach(function(o){ if (o.drv !== 'none') o.low = low; }); edited(); }
function dropLast() { draft.outputs.pop(); if (draft.master >= draft.outputs.length) draft.master = -1; edited(); }
function setBus(k, v) { draft[k] = +v; edited(); }
function setSr(k, v) { draft.sr[k] = +v; edited(); }

function syncExpander() {
  var d = drvInfo($('xDrv').value);
  $('xAddr').hidden = !d.i2c;
  $('xAddr').innerHTML = d.i2c ? addrOptions(d, 0x20) : '';
  $('xAdd').textContent = 'Add ' + (d.i2c ? d.ch : 8) + ' zones';
}
function addExpander() {
  var k = $('xDrv').value, d = drvInfo(k), a = +$('xAddr').value, n = d.i2c ? d.ch : 8, added = 0, c;
  while (added < n && draft.outputs.length < board.max && (c = firstFree(k, a)) >= 0) {
    draft.outputs.push(d.i2c ? {drv:k, addr:a, ch:c, low:lastLow} : {drv:k, ch:c, low:lastLow});
    added++;
  }
  showToast(added ? added + ' zones added' : draft.outputs.length >= board.max ? 'Limit of ' + board.max + ' zones reached' : 'That expander is already fully used', !added);
  if (added) edited();
}
function scanBus() {
  var f = $('busFound');
  f.textContent = 'Scanning...';
  apiFetch('/api/i2c?sda=' + draft.sda + '&scl=' + draft.scl + '&board=' + draft.preset).then(function(d){
    f.innerHTML = d.found.length ? d.found.map(function(a){
      return '<span>' + hex(a) + (a === draft.oledAddr ? ' display?' : ' expander?') + '</span>'; }).join('')
      : 'Nothing answered. Check power, SDA/SCL and pull-ups.';
  }).catch(function(e){ f.textContent = e.message; });
}

function testOut(i) {
  if (hwDirty()) { showToast('Save first, then test', true); return; }
  apiFetch('/api/zone', {
    method:'POST', headers:{'Content-Type':'application/json'},
    body: JSON.stringify({zone:i, action:'test'})
  }).then(function(){ showToast('Zone '+(i+1)+' on for 2 seconds'); refresh(); })
    .catch(function(e){ showToast(e.message, true); });
}
function discardBoard() { draft = copy(board.layout); if (opt) delays = {masterOn:opt.masterOn, masterOff:opt.masterOff}; pinSay('Tap a free pin to add it as the next zone.'); renderBoard(); }
function saveBoard() {
  var reboot = layoutDirty();
  $('hwSave').disabled = true;
  (delaysDirty() ? post('/api/options', delays) : Promise.resolve()).then(function(){
    if (reboot) return post('/api/board', draft).then(function(){
      $('hwBarMsg').textContent = 'Saved. Restarting the board...';
      waitForBoard(20);
    });
    $('hwSave').disabled = false;
    opt.masterOn = delays.masterOn; opt.masterOff = delays.masterOff;
    showToast('Saved'); renderBoard();
  }).catch(function(e){
    $('hwSave').disabled = false;
    $('hwBar').classList.add('err');
    $('hwBarMsg').textContent = e.message;
  });
}
function waitForBoard(tries) {
  setTimeout(function(){
    // A restarting board can leave a request hanging, so give each try 3 seconds
    Promise.race([fetch('/api/status'), new Promise(function(_, no){ setTimeout(no, 3000); })])
      .then(function(r){ if (!r.ok && r.status !== 401) throw 0; optRev = -1; return loadBoard(); }).then(function(){
      $('hwSave').disabled = false; refresh(); loadSettingsForm(); showToast('Board is back');
    }).catch(function(){
      if (tries > 0) return waitForBoard(tries - 1);
      $('hwSave').disabled = false;
      $('hwBarMsg').textContent = 'Saved, but the board has not come back yet. Reload this page in a moment.';
    });
  }, 2500);
}

// ── OTA upload ─────────────────────────────────
function startOTA(input) {
  var file = input.files[0];
  if (!file || !file.name.endsWith('.bin')) { showToast('Select a .bin file', true); return; }
  var pbar  = document.getElementById('pbar');
  var pfill = document.getElementById('pfill');
  var msg   = document.getElementById('otaMsg');
  pbar.style.display = 'block';
  msg.textContent = 'Uploading...';
  var fd = new FormData();
  fd.append('firmware', file);
  var xhr = new XMLHttpRequest();
  xhr.upload.onprogress = function(e){
    if (e.lengthComputable){
      var p = Math.round(e.loaded/e.total*100);
      pfill.style.width = p+'%';
      msg.textContent = 'Uploading... '+p+'%';
    }
  };
  xhr.onload = function(){
    if (xhr.status === 200){
      msg.textContent = 'Done! Rebooting...';
      showToast('Firmware updated!');
      setTimeout(function(){ location.reload(); }, 8000);
    } else {
      msg.textContent = 'Failed: '+xhr.responseText;
      showToast('Update failed', true);
    }
  };
  xhr.onerror = function(){ msg.textContent = 'Upload error'; showToast('Upload error', true); };
  xhr.open('POST','/api/ota');
  xhr.send(fd);
}

// ══════════════════════════════════════════════
//  MAIN STATUS POLL  (every 3 seconds)
//  Populates zones, weather, schedules.
//  On first call, syncs unit toggle from device.
// ══════════════════════════════════════════════
function refresh() {
  apiFetch('/api/status').then(function(d){

    // Zones
    if (d.rev !== optRev) loadOptions(d.rev);
    renderQueue(d);
    if (d.zones) { buildZoneCards(d.zones); renderGroups(); syncZoneSelect(); }
    $('sumMq').textContent = d.mqtt === 'off' ? 'Off' : d.mqtt === 'connected' ? 'Connected' : 'Not connected';

    // Weather
    if (d.weather) {
      currentWeather = d.weather;
      renderWeather();
    }
    setText(document.getElementById('wSkip'), d.rainSkip ? 'On (' + d.rainWhy.toLowerCase() + ')' : 'Off');
    setText(document.getElementById('devTime'), d.time || 'not set yet');
    setText(document.getElementById('fwChip'), d.chip || '--');
    if (d.ip && document.getElementById('wIP'))
      document.getElementById('wIP').textContent = d.ip;

    // Schedules
    if (d.schedules) buildSchedules(d.schedules);

    // Version
    if (d.version){
      var fv  = document.getElementById('fwVer');
      var fvw = document.getElementById('fwVerW');
      if (fv)  fv.textContent  = d.version;
      if (fvw) fvw.textContent = d.version;
    }

    // Sync unit toggle from device on very first poll only
    if (!unitReady) {
      unitIsImperial = d.imperial === true;
      var tog = document.getElementById('unitToggle');
      if (tog) tog.checked = unitIsImperial;
      syncUnitLabels();
      renderWeather();
      unitReady = true;
    }

  }).catch(function(e){ console.warn('Status poll failed:', e); });
}

setInterval(refresh, 3000);
loadSettingsForm();
refresh();
</script>
</body>
</html>
)HTMLRAW";