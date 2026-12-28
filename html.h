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
.tab{display:flex;align-items:center;gap:8px;font-family:var(--mono);font-size:.72rem;letter-spacing:.08em;text-transform:uppercase;padding:14px 20px;cursor:pointer;color:var(--muted);border-bottom:2px solid transparent;white-space:nowrap;transition:all .2s;background:none;border-top:none;border-left:none;border-right:none}
.tab:hover{color:var(--text)}
.tab.active{color:var(--accent);border-bottom-color:var(--accent)}
.panel{display:none;padding:28px 24px;max-width:960px;margin:0 auto}
.panel.active{display:block}
.stitle{font-family:var(--mono);font-size:.65rem;letter-spacing:.15em;text-transform:uppercase;color:var(--muted);margin-bottom:16px;display:flex;align-items:center;gap:10px}
.stitle::after{content:'';flex:1;height:1px;background:var(--border)}
.card{background:var(--surface);border:1px solid var(--border);border-radius:12px;padding:20px;margin-bottom:16px}
.cgrid{display:grid;grid-template-columns:repeat(auto-fill,minmax(232px,1fr));gap:16px;margin-bottom:28px}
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
/* Icons */
.ic{width:18px;height:18px;flex:none;fill:none;stroke:currentColor;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round}
.btn:has(.ic){display:inline-flex;align-items:center;justify-content:center;gap:8px}
.btn .ic{width:16px;height:16px;margin:-2px 0}
.btn.sq{padding-left:11px;padding-right:11px}
.logo{display:flex;align-items:center;gap:8px}
.wx{display:block;width:100%;height:100%;overflow:visible}
@media (prefers-reduced-motion:no-preference){
  .live .wx-spin{animation:wxspin 40s linear infinite}
  .live .wx-fall{animation:wxfall 1.3s ease-in infinite}
  .live .wx-slow{animation-duration:3.4s;animation-timing-function:linear}
  .live .wx-flash{animation:wxflash 4s infinite}
  .live .wx-drift{animation:wxdrift 5s ease-in-out infinite alternate}
  .live .wx-twinkle{animation:wxtwinkle 3s ease-in-out infinite alternate}
}
@keyframes wxspin{to{transform:rotate(360deg)}}
@keyframes wxfall{0%{opacity:0;translate:1px -5px}30%,70%{opacity:1}100%{opacity:0;translate:-2px 7px}}
@keyframes wxflash{0%,86%,92%,100%{opacity:1}89%,95%{opacity:.25}}
@keyframes wxdrift{from{transform:translateX(-2px)}to{transform:translateX(2px)}}
@keyframes wxtwinkle{from{opacity:.35}to{opacity:1}}
/* Skip card */
.skipc{display:flex;align-items:center;gap:14px;flex-wrap:wrap;padding:16px 18px;margin-bottom:28px}
.skipc .pic{width:52px;height:52px;flex:none}
.skipc .txt{flex:1 1 140px;min-width:0}
.skipc .txt b{display:block;font-size:1rem;line-height:1.35}
.skipc .txt small{display:block;font-size:.84rem;line-height:1.45;color:#8ea0b8;margin-top:2px}
.skipc .acts{display:flex;gap:8px;margin-left:auto}
.skipc.rain{border-color:var(--accent2)}
.skipc.off{border-color:var(--warn)}
.link{background:none;border:none;padding:0;color:#7dd3fc;font:inherit;text-decoration:underline;text-underline-offset:3px;cursor:pointer}
#rAhead,#rChance{font-family:var(--body);font-size:.9rem}
@media(min-width:601px){.rgrid{grid-template-columns:300px 200px}}
/* Weather */
.wnow{padding:22px 24px 0;margin-bottom:28px;overflow:hidden}
.wtop{display:flex;align-items:center;gap:20px}
.wbig{width:108px;height:108px;flex:none}
.wtemp{font-size:3.4rem;font-weight:300;line-height:1;letter-spacing:-.03em;color:var(--text)}
.wdesc{color:#a9b8cc;font-size:1rem;margin-top:6px}
.wdesc::first-letter{text-transform:uppercase}
.wstats{display:flex;flex-wrap:wrap;gap:8px 26px;margin:18px 0 0;font-size:.86rem;color:#8ea0b8}
.wstats div{display:flex;align-items:center;gap:8px}
.wstats .ic{color:var(--accent2)}
.wstats b{color:var(--text);font-weight:500}
.quote{display:flex;align-items:center;gap:14px;width:calc(100% + 48px);margin:20px -24px 0;padding:15px 24px;background:rgba(14,165,233,.08);border:none;border-top:1px solid var(--border);color:var(--text);font-family:var(--body);font-size:.95rem;line-height:1.45;text-align:left;cursor:pointer}
.quote span{flex:1}
.quote .ic{color:#8ea0b8}
.quote:focus-visible,.link:focus-visible{outline:2px solid var(--accent2);outline-offset:-2px}
.hours{display:flex;gap:4px;overflow-x:auto;padding:14px 10px;margin-bottom:28px;scrollbar-width:thin;scrollbar-color:var(--border) transparent}
.hour{flex:1 0 66px;text-align:center;font-size:.82rem;color:#8ea0b8}
.hour .pic{width:40px;height:40px;margin:6px auto}
.hour b{display:block;color:var(--text);font-weight:500;font-size:1rem}
.pop{color:#5cc8ff;min-height:1.3em}
.days{padding:6px 18px;margin-bottom:28px}
.day{display:grid;grid-template-columns:44px 38px minmax(74px,1fr) 34px minmax(50px,2fr) 34px;gap:10px;align-items:center;min-height:56px;border-bottom:1px solid rgba(30,48,80,.6);font-size:.95rem}
.day:last-child{border-bottom:none}
.day .pic{width:38px;height:38px}
.day .pop{font-size:.84rem;line-height:1.3}
.day .pop small{display:block;font-size:.75rem;color:#8ea0b8}
.day .lo{color:#8ea0b8;text-align:right}
.bar{height:5px;border-radius:3px;background:var(--surface2);position:relative}
.bar i{position:absolute;top:0;bottom:0;min-width:5px;border-radius:3px;background:linear-gradient(90deg,#38bdf8,#ffb84d)}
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
.gname{flex:1 1 120px;min-width:0}
#gNew{margin-top:14px}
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
  .tab{flex:1;flex-direction:column;gap:5px;padding:10px 2px 9px;font-size:.6rem;letter-spacing:0;text-transform:none}
  .tab .ic{width:22px;height:22px}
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
  /* Weather and skip */
  .wnow{padding:18px 18px 0}
  .wbig{width:92px;height:92px}
  .wtemp{font-size:3rem}
  .quote{width:calc(100% + 36px);margin-left:-18px;padding:15px 18px}
  .days{padding:4px 14px}
  .day{gap:7px;grid-template-columns:36px 34px minmax(56px,1fr) 30px minmax(44px,1.4fr) 30px}
  .day .pic{width:34px;height:34px}
  .skipc{padding:14px}
  .skipc.off .acts{width:100%}
  .skipc.off .btn{flex:1}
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
<svg width="0" height="0" style="position:absolute" aria-hidden="true"><defs>
<linearGradient id="gS" x1="0" y1="0" x2="1" y2="1"><stop offset="0" stop-color="#ffe066"/><stop offset="1" stop-color="#ff9a3c"/></linearGradient>
<linearGradient id="gM" x1="0" y1="0" x2="1" y2="1"><stop offset="0" stop-color="#f4f1ff"/><stop offset="1" stop-color="#a5b4fc"/></linearGradient>
<linearGradient id="gC" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#f8fbff"/><stop offset="1" stop-color="#b6c6de"/></linearGradient>
<linearGradient id="gD" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#93a5c2"/><stop offset="1" stop-color="#5a6c8c"/></linearGradient>
</defs>
<symbol id="i-zones" viewBox="0 0 24 24"><path d="M12 21v-8M8.5 21h7M9.5 13h5M12 9.5V4M8.8 10C8 7.3 5.9 6 3.5 6.5M15.2 10c.8-2.7 2.9-4 5.3-3.5"/></symbol>
<symbol id="i-weather" viewBox="0 0 24 24"><path d="M8.2 20h8.6a3.9 3.9 0 0 0 .5-7.77 5.6 5.6 0 0 0-10.7-.7A4.3 4.3 0 0 0 8.2 20zM9 3.5V5M3.7 5.7l1.1 1.1M14.3 5.7l-1.1 1.1M5.4 9.2A3.7 3.7 0 0 1 11.7 7.5"/></symbol>
<symbol id="i-schedules" viewBox="0 0 24 24"><path d="M6.5 5h11A2.5 2.5 0 0 1 20 7.5v10a2.5 2.5 0 0 1-2.5 2.5h-11A2.5 2.5 0 0 1 4 17.5v-10A2.5 2.5 0 0 1 6.5 5zM4 10h16M8.5 3v4M15.5 3v4M12 12.8v2.7l1.9 1.2"/></symbol>
<symbol id="i-outputs" viewBox="0 0 24 24"><path d="M9 6.5h6A2.5 2.5 0 0 1 17.5 9v6a2.5 2.5 0 0 1-2.5 2.5H9A2.5 2.5 0 0 1 6.5 15V9A2.5 2.5 0 0 1 9 6.5zM10 3.5v3M14 3.5v3M10 17.5v3M14 17.5v3M3.5 10h3M3.5 14h3M17.5 10h3M17.5 14h3"/></symbol>
<symbol id="i-settings" viewBox="0 0 24 24"><path d="M4 7.5h8M18 7.5h2M4 16.5h2M12 16.5h8"/><circle cx="15" cy="7.5" r="2.7"/><circle cx="9" cy="16.5" r="2.7"/></symbol>
<symbol id="i-ota" viewBox="0 0 24 24"><path d="M12 15.5V4M7.5 8.5 12 4l4.5 4.5M4.5 14.5v3A2.5 2.5 0 0 0 7 20h10a2.5 2.5 0 0 0 2.5-2.5v-3"/></symbol>
<symbol id="i-skip" viewBox="0 0 24 24"><path d="M5.5 6v12l9.5-6zM18.5 6v12"/></symbol>
<symbol id="i-stop" viewBox="0 0 24 24"><path d="M8.5 7h7A1.5 1.5 0 0 1 17 8.5v7a1.5 1.5 0 0 1-1.5 1.5h-7A1.5 1.5 0 0 1 7 15.5v-7A1.5 1.5 0 0 1 8.5 7z"/></symbol>
<symbol id="i-play" viewBox="0 0 24 24"><path d="M7.5 5.5v13l11-6.5z"/></symbol>
<symbol id="i-x" viewBox="0 0 24 24"><path d="m7 7 10 10M17 7 7 17"/></symbol>
<symbol id="i-again" viewBox="0 0 24 24"><path d="M19.5 12a7.5 7.5 0 1 1-2.3-5.4M19.5 3.5v4.2h-4.2"/></symbol>
<symbol id="i-drop" viewBox="0 0 24 24"><path d="M12 3.5c3.4 4 6 7.2 6 10.5a6 6 0 0 1-12 0c0-3.3 2.6-6.5 6-10.5z"/></symbol>
<symbol id="i-humid" viewBox="0 0 24 24"><path d="M9 4c2.7 3.2 4.7 5.6 4.7 8.2a4.7 4.7 0 0 1-9.4 0C4.3 9.6 6.3 7.2 9 4zM17 12.5c1.6 1.9 2.7 3.3 2.7 4.8a2.7 2.7 0 0 1-5.4 0c0-1.5 1.1-2.9 2.7-4.8z"/></symbol>
<symbol id="i-wind" viewBox="0 0 24 24"><path d="M3.5 9h10.2a2.6 2.6 0 1 0-2.5-3.4M3.5 13h14.3a2.7 2.7 0 1 1-2.6 3.5M3.5 17h6.7a2 2 0 1 1-1.9 2.6"/></symbol>
</svg>

<div class="lock" id="lock" hidden>
  <form onsubmit="return unlock()">
    <div class="logo">HydraSprink</div>
    <input type="password" id="lockPin" inputmode="numeric" autocomplete="current-password" aria-label="PIN" placeholder="PIN">
    <button class="btn primary">Unlock</button>
    <p id="lockMsg" role="alert"></p>
  </form>
</div>

<header>
  <div class="logo"><svg class="ic" aria-hidden="true"><use href="#i-drop"/></svg>HydraSprink</div>
  <div style="text-align:right">
    <div class="htime" id="htime">--:--:--</div>
    <div class="hdate" id="hdate"></div>
  </div>
</header>

<div class="tabs">
  <button class="tab active" onclick="showTab('zones')"     id="tab-zones"><svg class="ic" aria-hidden="true"><use href="#i-zones"/></svg>Zones</button>
  <button class="tab"        onclick="showTab('weather')"   id="tab-weather"><svg class="ic" aria-hidden="true"><use href="#i-weather"/></svg>Weather</button>
  <button class="tab"        onclick="showTab('schedules')" id="tab-schedules"><svg class="ic" aria-hidden="true"><use href="#i-schedules"/></svg>Schedules</button>
  <button class="tab"        onclick="showTab('outputs')"   id="tab-outputs"><svg class="ic" aria-hidden="true"><use href="#i-outputs"/></svg>Outputs</button>
  <button class="tab"        onclick="showTab('settings')"  id="tab-settings"><svg class="ic" aria-hidden="true"><use href="#i-settings"/></svg>Settings</button>
  <button class="tab"        onclick="showTab('ota')"       id="tab-ota"><svg class="ic" aria-hidden="true"><use href="#i-ota"/></svg>Firmware</button>
</div>

<!-- ══════════════════ ZONES ══════════════════ -->
<div class="panel active" id="panel-zones">
  <div id="setupCard" class="card" hidden>
    <p style="font-weight:700;margin-bottom:6px">Pick your board to get started</p>
    <p class="hint" style="margin:0 0 14px">No outputs are set up yet, so no pins are being driven. Choose your board and the right pins are filled in for you.</p>
    <button class="btn primary" onclick="showTab('outputs')">Set up outputs</button>
  </div>
  <div id="zoneArea">
    <p class="stitle">Next Watering</p>
    <div class="card skipc" id="skipCard">
      <div class="pic" id="skPic" hidden></div>
      <div class="txt" aria-live="polite"><b id="skMain">Connecting...</b><small id="skSub"></small></div>
      <div class="acts" id="skActs"></div>
    </div>
    <p class="stitle">Quick Actions</p>
    <div class="card qa-bar" style="display:flex;gap:12px;flex-wrap:wrap;align-items:center;margin-bottom:28px">
      <button class="btn danger" onclick="stopAll()"><svg class="ic" aria-hidden="true"><use href="#i-stop"/></svg>Stop All Zones</button>
      <span style="color:var(--border)">|</span>
      <div class="qa-seq" id="seqIdle" style="display:flex;gap:8px;align-items:center;flex-wrap:wrap">
        <input type="number" id="seqMin" value="5" min="1" max="180" aria-label="Minutes per zone"
          style="width:62px;background:var(--surface2);border:1px solid var(--border);color:var(--text);border-radius:6px;padding:6px 8px;font-family:var(--mono);font-size:.75rem;outline:none;text-align:center">
        <span class="tlbl">min each</span>
        <button class="btn primary" onclick="runSequence()"><svg class="ic" aria-hidden="true"><use href="#i-play"/></svg>Run All</button>
      </div>
      <div id="seqBusy" style="display:flex;gap:10px;align-items:center;flex-wrap:wrap" hidden>
        <span id="seqText" style="font-size:.85rem"></span>
        <button class="btn" onclick="skipNext()">Next zone</button>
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
  <div class="note" id="wErr" hidden></div>
  <div class="card wnow">
    <div class="wtop">
      <div class="wbig" id="wIcon"></div>
      <div>
        <div class="wtemp" id="wTemp">--</div>
        <div class="wdesc" id="wDesc">Loading...</div>
      </div>
    </div>
    <div class="wstats">
      <div><svg class="ic" aria-hidden="true"><use href="#i-drop"/></svg>Rain, last hour <b id="wRain">--</b></div>
      <div><svg class="ic" aria-hidden="true"><use href="#i-humid"/></svg>Humidity <b id="wHumid">--</b></div>
      <div><svg class="ic" aria-hidden="true"><use href="#i-wind"/></svg>Wind <b id="wWind">--</b></div>
    </div>
    <button class="quote" id="wQuote" onclick="newQuote()" title="Another one" hidden><span id="wQuoteText"></span><svg class="ic" aria-hidden="true"><use href="#i-again"/></svg></button>
  </div>

  <div id="fcArea" hidden>
    <p class="stitle">Next 24 Hours</p>
    <div class="card hours" id="fcHours" tabindex="0" aria-label="Forecast for the next 24 hours"></div>
    <p class="stitle">5-Day Forecast</p>
    <div class="card days" id="fcDays"></div>
  </div>

  <p class="stitle" id="rainTitle">Rain Skip</p>
  <div class="card">
    <p style="font-weight:700;margin-bottom:14px" id="wSkip">--</p>
    <div class="fgrid rgrid" style="margin-bottom:0">
      <div class="ff"><label for="rAhead">Skip schedules for</label><select id="rAhead" onchange="saveRain()">
        <option value="120">Rain anywhere in the forecast</option>
        <option value="72">Rain in the next 3 days</option>
        <option value="48">Rain in the next 2 days</option>
        <option value="24">Rain in the next 24 hours</option>
        <option value="12">Rain in the next 12 hours</option>
        <option value="0">Rain right now only</option>
        <option value="-1">Never skip for weather</option></select></div>
      <div class="ff" id="rChanceBox"><label for="rChance">When the chance is</label><select id="rChance" onchange="saveRain()">
        <option value="0">Any chance</option><option value="30">30% or more</option><option value="50">50% or more</option><option value="70">70% or more</option></select></div>
    </div>
    <p class="hint" style="margin-top:2px" id="rHint"></p>
  </div>
  <div class="brow" style="justify-content:space-between">
    <span class="hint" style="margin:0">Weather from OpenWeatherMap</span>
    <button class="btn" onclick="forceWeather()"><svg class="ic" aria-hidden="true"><use href="#i-again"/></svg>Refresh now</button>
  </div>
</div>

<!-- ══════════════════ SCHEDULES ══════════════════ -->
<div class="panel" id="panel-schedules">
  <p class="stitle">Active Schedules</p>
  <p class="hint" id="seaNote" style="margin:-6px 0 14px" hidden></p>
  <p class="hint" id="skipNote" style="margin:-6px 0 14px;color:#7dd3fc" hidden></p>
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
    <p class="hint">When to skip for rain is set on the <button class="link" onclick="goRain()">Weather page</button>.</p>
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
    <p class="hint">Address now: <span id="wIP">--</span>. Also answers at http://<span id="hostEx">hydrasprink</span>.local, so a new IP address won't lose it.</p>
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
      <svg class="ic" style="width:44px;height:44px;color:var(--accent);stroke-width:1.4" aria-hidden="true"><use href="#i-ota"/></svg>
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
  renderForecast(); renderWeather();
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

// ── Weather pictures ───────────────────────────
// Drawn here from a few parts, so they need no internet. ids are OpenWeatherMap condition codes.
var WX = {
  sun: function(x, y, s) {
    var r = '';
    for (var a = 0; a < 360; a += 45) r += '<path d="M0-17.5V-22" transform="rotate(' + a + ')"/>';
    return '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')"><g class="wx-spin" stroke="#ffb84d" stroke-width="3.6" stroke-linecap="round">' + r + '</g><circle r="12" fill="url(#gS)"/></g>';
  },
  moon: function(x, y, s, stars) {
    return '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')"><path d="M5-17.5A18 18 0 1 0 17.5 5 14.5 14.5 0 0 1 5-17.5z" fill="url(#gM)"/>' +
      (stars ? '<g class="wx-twinkle" fill="#dfe4ff"><circle cx="13" cy="-13" r="1.9"/><circle cx="20" cy="-4" r="1.3"/><circle cx="21" cy="-18" r="1.2"/></g>' : '') + '</g>';
  },
  cloud: function(x, y, s, dark) {
    return '<path transform="translate(' + x + ' ' + y + ') scale(' + s + ')" d="M-13 11h27a9.5 9.5 0 0 0 1.5-18.9A13.5 13.5 0 0 0-10.7-11 11 11 0 0 0-13 11z" fill="url(#' + (dark ? 'gD' : 'gC') + ')"/>';
  },
  drops: function(xs, len, y) {
    return '<g stroke="#38bdf8" stroke-width="3.4" stroke-linecap="round">' + xs.map(function(x, i) {
      var t = y + (i % 2) * 3; return '<path class="wx-fall" style="animation-delay:-' + (i * .37).toFixed(2) + 's" d="M' + x + ' ' + t + 'l' + (-len * .3).toFixed(1) + ' ' + len + '"/>'; }).join('') + '</g>';
  },
  flakes: function(xs, y) {
    return '<g stroke="#e0f2fe" stroke-width="2.2" stroke-linecap="round">' + xs.map(function(x, i) {
      return '<g class="wx-fall wx-slow" style="animation-delay:-' + (i * .8).toFixed(1) + 's"><path transform="translate(' + x + ' ' + (y + (i % 2) * 5) + ')" d="M0-4.2V4.2M-3.6-2.1 3.6 2.1M-3.6 2.1 3.6-2.1"/></g>'; }).join('') + '</g>';
  },
  bolt: '<path class="wx-flash" d="M35 37h-9.5L22 49h6.5L25.5 60 39 45h-7z" fill="#ffd43b"/>',
  lines: function(color, rows) {
    return '<g fill="none" stroke="' + color + '" stroke-width="3.6" stroke-linecap="round" class="wx-drift">' + rows.map(function(d) { return '<path d="' + d + '"/>'; }).join('') + '</g>';
  }
};
function wxParts(id, night) {
  var g = Math.floor(id / 100), sky = night ? WX.moon : WX.sun, C = WX.cloud;
  if (id === 800) return night ? WX.moon(30, 33, 1.25, true) : WX.sun(32, 32, 1.25);
  if (id === 801) return sky(night ? 26 : 27, 26, 1.05, night) + C(41, 45, .72);
  if (id === 802) return sky(43, 20, .78) + C(29, 38, 1.12);
  if (g === 8)    return C(41, 24, .82, true) + C(28, 38, 1.12);
  if (g === 2)    return C(41, 18, .72, true) + C(30, 25, 1.12, true) + (id < 210 || id >= 230 ? WX.drops([17, 47], 9, 42) : '') + WX.bolt;
  if (g === 3)    return C(31, 25, 1.12) + WX.drops([20, 30, 40], 4, 43);
  if (id === 511 || (id >= 611 && id <= 616)) return C(31, 25, 1.12, true) + WX.drops([20, 41], 9, 42) + WX.flakes([31], 48);
  if (g === 6)    return C(31, 25, 1.12) + WX.flakes(id === 602 || id === 622 ? [17, 26, 35, 44] : [21, 31, 41], 45);
  if (id === 500 || id === 520) return sky(43, 18, .7) + C(29, 29, 1.05) + WX.drops([20, 30, 40], 8, 45);
  if (g === 5)    return id === 501 || id === 521 ? C(31, 25, 1.12) + WX.drops([20, 30, 40], 10, 42)
                       : C(41, 18, .72, true) + C(30, 25, 1.12, true) + WX.drops([14, 23, 32, 41, 48], 12, 41);
  if (id === 781) return '<g fill="none" stroke="#93a5c2" stroke-width="4.2" stroke-linecap="round"><path d="M12 14h40M17 23h31M23 32h21M28 41h13M31 50h6"/></g>';
  if (id === 771) return WX.lines('#93a5c2', ['M8 24h30a7 7 0 1 0-6.7-9', 'M8 35h40a7.5 7.5 0 1 1-7.2 9.5', 'M8 46h18a5.5 5.5 0 1 1-5.2 7']);
  if (g === 7) {
    var tan = [731, 751, 761].indexOf(id) >= 0;
    return tan ? WX.lines('#e0b36a', ['M10 22h30M47 22h7', 'M16 32h38', 'M10 42h8M25 42h27']) : C(31, 24, 1.05, id === 711 || id === 762) + WX.lines('#93a5c2', ['M12 45h30M49 45h4', 'M17 54h35']);
  }
  return C(31, 33, 1.12, true);
}
function wxIcon(id, night, live) {
  return '<svg class="wx' + (live ? ' live' : '') + '" viewBox="0 0 64 64" aria-hidden="true">' + wxParts(id, night) + '</svg>';
}
function ico(n) { return '<svg class="ic" aria-hidden="true"><use href="#i-' + n + '"/></svg>'; }

// ── Lines for the weather page ─────────────────
// Written for HydraSprink. Smoke, ash and tornadoes get plain advice instead of a joke.
var LINES = {
  clear: ['Clear skies. The lawn has filed a formal request for water.', 'Not a cloud in the sky. They unionized and took the day off.', 'Great day to stand outside with a hose and think about life.', 'The sun is working overtime. Please tip your sprinkler.', 'Blue skies all day. Somewhere a weather presenter is taking full credit.', 'Perfect weather for telling the neighbors how green your grass is.'],
  night: ['Clear night. The slugs have made dinner reservations.', 'Stars out, hoses off.', 'Quiet out there. The raccoons will be handling your bins shortly.', 'Moonlight: free, and uses zero gallons.', 'The grass is asleep. Use your indoor sprinkler voice.'],
  hot: ['The grass called. It was mostly just screaming.', 'Hot enough that the weeds are considering relocation.', 'The birdbath is now a hot tub.', 'Your tomatoes are pre-roasting. Convenient.', 'Even the garden gnome took his hat off.', 'The scarecrow is asking about sunscreen.'],
  cold: ['The grass is crunchy today. That is not a compliment.', 'The garden gnome would like to come inside now.', 'Winter: when doing nothing counts as lawn care.', 'Cold enough to see your sprinkler\'s breath.', 'The hose has chosen a shape and will be keeping it.'],
  clouds: ['Cloudy, with a chance of doing it tomorrow.', 'The clouds are just standing around like a road crew.', 'It might rain, it might not. The sky is keeping its options open.', 'Gray skies. Very flattering light for the weeds.', 'The clouds are on a break. A long one.', 'Overcast: the sky\'s way of saying "we\'ll see."'],
  rain: ['Free water! Act natural.', 'The sky is doing your chores. Don\'t make it weird.', 'Your sprinklers have been replaced by a much larger competitor.', 'The car you just washed sends its regards.', 'The sky has offered to cover this month\'s water bill.', 'The worms would like to thank everyone for coming.'],
  drizzle: ['Drizzle: all of the wet, none of the commitment.', 'The sky found its mist setting.', 'It\'s not rain, it\'s the sky clearing its throat.', 'Just enough water to ruin your hair and help nobody\'s lawn.'],
  soon: ['Rain is on the way. Your sprinkler just put its feet up.', 'Rain is coming. Wash the car now to make sure.', 'The clouds have a delivery scheduled. No signature required.', 'Rain ahead. Somebody must have planned a barbecue.', 'The forecast says rain. The forecast has said a lot of things.', 'Bring an umbrella and it won\'t rain. That\'s just science.'],
  thunder: ['The sky is moving furniture again.', 'The dog would like to speak to whoever is in charge of this.', 'Maybe put down the metal rake.', 'Loud, dramatic and over in an hour. We\'ve all been to that meeting.', 'Nature\'s way of asking who is still on the roof.'],
  snow: ['Finally, a lawn that looks as good as the neighbors\'.', 'Your grass is fine. It\'s just under a blanket.', 'Time to trade the sprinkler for a shovel. Sorry.', 'The garden gnome was last seen right about here.', 'Every snowflake is unique, which is no comfort when you\'re shoveling.'],
  fog: ['Fog: the weather\'s loading screen.', 'If you can\'t see the weeds, they don\'t count.', 'The lawn is out there somewhere. Have faith.', 'Low visibility. A great day to look like you mowed.'],
  wind: ['Windy. Congratulations, you are now watering the neighbor\'s yard.', 'Hold on to your trampoline.', 'Great news: your leaves are someone else\'s leaves now.', 'Free hairstyles for everyone.'],
  dust: ['Free topsoil delivery. Unfortunately, it\'s yours.', 'Dusty out there. Your car is now beige.', 'The yard is on the move.'],
  smoke: ['Smoky air today. Check the air quality before working outside.'],
  ash: ['Ash in the air. Stay indoors if you can and follow local advice.'],
  tornado: ['Tornado reported. Take shelter and follow local alerts.']
};
function moodOf(w) {
  var g = Math.floor(w.id / 100);
  if (!w.id) return '';
  if (w.id === 781) return 'tornado';
  if (w.id === 762) return 'ash';
  if (w.id === 711) return 'smoke';
  if (g === 2) return 'thunder';
  if (g === 6 || w.id === 511) return 'snow';
  if (g === 5) return 'rain';
  if (g === 3) return 'drizzle';
  if (w.id === 731 || w.id === 751 || w.id === 761) return 'dust';
  if (w.id === 771 || w.windMs >= 11) return 'wind';
  if (g === 7) return 'fog';
  if (rainComing) return 'soon';
  if (w.tempC >= 32) return 'hot';
  if (w.tempC <= 2) return 'cold';
  return w.id >= 802 ? 'clouds' : w.night ? 'night' : 'clear';
}
var mood = '', line = -1, rainComing = false;
function newQuote() {                  // a random one that suits the weather, never the same twice in a row
  var list = LINES[mood] || [], n = list.length;
  line = n < 2 ? n - 1 : line < 0 ? Math.floor(Math.random() * n) : (line + 1 + Math.floor(Math.random() * (n - 1))) % n;
  $('wQuote').hidden = !n;
  setText($('wQuoteText'), list[line] || '');
}

// ── Weather render ─────────────────────────────
function temp(c) { return Math.round(unitIsImperial ? c*9/5+32 : c) + '°'; }
function rainText(mm) { return unitIsImperial ? (mm/25.4 && mm/25.4 < .01 ? '<0.01' : (mm/25.4).toFixed(2)) + ' in' : (mm||0).toFixed(1) + ' mm'; }
function setPic(el, id, night, live) {   // redraw only on a change, so it doesn't restart its movement
  var k = id + '/' + !!night;
  if (el.dataset.k !== k) { el.dataset.k = k; el.innerHTML = wxIcon(id, night, live); }
}
function renderWeather() {
  if (!currentWeather) return;
  var w = currentWeather, known = w.id > 0;
  setPic($('wIcon'), w.id, w.night, true);
  setText($('wTemp'), known ? temp(w.tempC) + (unitIsImperial ? 'F' : 'C') : '--');
  setText($('wDesc'), !w.key ? 'Weather is not set up yet' : w.description || '--');
  setText($('wHumid'), known ? Math.round(w.humidity) + '%' : '--');
  setText($('wRain'), known ? rainText(w.rainMm) : '--');
  setText($('wWind'), known ? unitIsImperial ? Math.round(w.windMs*2.237) + ' mph' : Math.round(w.windMs*3.6) + ' km/h' : '--');
  var note = !w.key ? '<b>See the forecast and skip watering for rain.</b> It needs a free key from openweathermap.org. <button class="link" onclick="goKey()">Add your key</button>' : esc(w.error || '');
  if ($('wErr').dataset.k !== note) { $('wErr').dataset.k = note; $('wErr').innerHTML = note; $('wErr').hidden = !note; }
  var m = moodOf(w);
  if (forecast && m !== mood) { mood = m; line = -1; newQuote(); }
}

// ── Forecast ───────────────────────────────────
var fcRev = -1, forecast = null;
function loadForecast(rev) {
  return apiFetch('/api/forecast').then(function(d){ fcRev = rev; forecast = d; renderForecast(); }).catch(function(){});
}
function renderForecast() {
  var f = forecast;
  if (!f) return;
  $('fcArea').hidden = !f.days.length;
  rainComing = f.days.some(function(d){ return /^[2356]/.test(d.id); });
  $('fcHours').innerHTML = f.hours.map(function(h){
    return '<div class="hour">' + h.t + '<div class="pic">' + wxIcon(h.id, h.night) + '</div><b>' + temp(h.temp) + '</b><div class="pop">' + (h.pop ? h.pop + '%' : '') + '</div></div>'; }).join('');
  var lo = Math.min.apply(null, f.days.map(function(d){ return d.lo; })), span = Math.max.apply(null, f.days.map(function(d){ return d.hi; })) - lo || 1;
  $('fcDays').innerHTML = f.days.map(function(d, i){
    return '<div class="day"><span title="' + d.date + '">' + d.day + '</span><div class="pic">' + wxIcon(d.id) + '</div>' +
      '<div class="pop">' + (d.pop ? d.pop + '%' : '') + (d.mm ? '<small>' + rainText(d.mm) + '</small>' : '') + '</div>' +
      '<span class="lo">' + temp(d.lo) + '</span><div class="bar"><i style="left:' + ((d.lo-lo)/span*100).toFixed(0) + '%;right:' + (100-(d.hi-lo)/span*100).toFixed(0) + '%"></i></div><span>' + temp(d.hi) + '</span></div>'; }).join('');
  renderWeather();
}

// ── Skip card and rain rule ────────────────────
// The next schedule that will come due, by the controller's own clock ("Mon 05:12")
function nextRun(d) {
  var p = (d.time || '').split(' '), today = ['Sun','Mon','Tue','Wed','Thu','Fri','Sat'].indexOf(p[0]), best = null;
  if (today < 0) return null;
  var t = p[1].split(':'), now = +t[0]*60 + +t[1];
  (d.schedules || []).forEach(function(s){
    if (!s.enabled) return;
    for (var k = 0; k < 8; k++) {
      var at = k*1440 + s.hour*60 + s.minute;
      if (!(s.days >> ((today+k) % 7) & 1) || at <= now) continue;
      if (!best || at < best.at) best = {at:at, s:s, day: k === 0 ? 'today' : k === 1 ? 'tomorrow' : ['Sun','Mon','Tue','Wed','Thu','Fri','Sat'][(today+k) % 7]};
      break;
    }
  });
  var g = best && best.s.group !== undefined && opt && opt.groups[best.s.group];
  return best && {who: esc(g ? g.name : zoneLabel(best.s.zone)), when: best.day + ' ' + String(best.s.hour).padStart(2,'0') + ':' + String(best.s.minute).padStart(2,'0')};
}
var skipKey = '';
function renderSkip(d) {
  var w = d.weather || {}, n = nextRun(d), main, sub = '', acts, cls = '';
  var next = n ? n.who + ', ' + n.when : '';
  var paused = opt && opt.season[new Date().getMonth()] === 0;
  var skip = '<button class="btn" onclick="skipDays(false)" title="Skip schedules for 24 hours">' + ico('skip') + 'Skip</button>';
  if (d.skipTo) {
    cls = 'off'; main = 'Skipping until ' + esc(d.skipTo); sub = 'Zones you start yourself still run.';
    acts = '<button class="btn" onclick="skipDays(true)">+1 day</button><button class="btn primary" onclick="skipStop()">' + ico('play') + 'Resume</button>';
  } else if (!n) {
    main = !(d.schedules || []).length ? 'No schedules yet' : !d.time ? 'Waiting for the clock' : 'All schedules are off';
    sub = !(d.schedules || []).length ? '<button class="link" onclick="showTab(\'schedules\')">Add one</button> to water automatically.' : !d.time ? 'Schedules start once the controller has internet time.' : '';
    acts = '';
  } else if (d.rainSkip) {
    cls = 'rain'; main = 'Skipping for rain'; acts = skip;
    sub = esc(d.rainWhy) + '. <button class="link" onclick="goRain()">Change</button>';
  } else {
    main = next; acts = skip;
    sub = paused ? 'Paused this month by seasonal adjustment.' : w.key ? w.id ? temp(w.tempC) + ' and ' + esc(w.description) + (forecast && forecast.days.length && !rainComing ? '. No rain in the forecast.' : '') : 'Waiting for the weather.' : '<button class="link" onclick="goKey()">Set up weather</button> to skip for rain.';
  }
  var key = [cls, main, sub, acts].join('|');
  if (key !== skipKey) {
    skipKey = key;
    $('skipCard').className = 'card skipc ' + cls;
    $('skMain').innerHTML = main; $('skSub').innerHTML = sub; $('skActs').innerHTML = acts;
  }
  $('skPic').hidden = !w.id;
  if (w.id) setPic($('skPic'), w.id, w.night);
  setText($('wSkip'), d.skipTo ? 'Schedules are skipped until ' + d.skipTo : d.rainSkip ? 'Skipping: ' + d.rainWhy.charAt(0).toLowerCase() + d.rainWhy.slice(1) : 'Not skipping');
  $('skipNote').hidden = !(d.schedules || []).length || !(d.skipTo || d.rainSkip);
  setText($('skipNote'), d.skipTo ? 'Skipped until ' + d.skipTo + '.' : 'Skipping for rain: ' + d.rainWhy + '.');
}
function skipDays(add) {
  post('/api/skip', {hours:24, add:add}).then(function(){ showToast(add ? 'One more day' : 'Schedules skipped for 24 hours'); refresh(); }).catch(fail);
}
function skipStop() { post('/api/skip', {hours:0}).then(function(){ showToast('Schedules are back on'); refresh(); }).catch(fail); }
function goRain() { showTab('weather'); $('rainTitle').scrollIntoView({behavior:'smooth'}); }
function goKey() {
  showTab('settings');
  var a = $('cfgApi'), box = a.closest('details');
  box.open = true; box.scrollIntoView({behavior:'smooth', block:'center'}); a.focus({preventScroll:true});
}
function pickOption(sel, v, text) {     // a value set through the API may not be in the list
  if (![].some.call(sel.options, function(o){ return +o.value === v; })) sel.add(new Option(text, v));
  sel.value = v;
}
function syncRain() {
  var a = +$('rAhead').value;
  $('rChanceBox').hidden = a <= 0;
  setText($('rHint'), a < 0 ? 'A wired rain sensor still skips.' : a === 0 ? 'Skips while it is raining, and for the hour after.' :
    a > 72 ? 'Even light rain five days out stops watering today. In hot weather, pick a shorter time or a higher chance so the garden doesn\'t dry out.' : 'Rain right now always skips too.');
}
function saveRain() {
  syncRain();
  post('/api/settings', {rainAhead:+$('rAhead').value, rainChance:+$('rChance').value}).then(function(){ showToast('Rain skip saved'); refresh(); }).catch(fail);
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
    var acts = '<button class="btn" onclick="editSchedule(' + i + ')">Edit</button><button class="btn danger sq" aria-label="Delete schedule" onclick="sure(this,function(){delSchedule(' + i + ')})">' + ico('x') + '</button>';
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
    pickOption($('rAhead'), d.rainAhead, 'Rain in the next ' + d.rainAhead + ' hours'); pickOption($('rChance'), d.rainChance, d.rainChance + '% or more'); syncRain();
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
      if (d.weather.rev !== fcRev) loadForecast(d.weather.rev);
    }
    renderSkip(d);
    setText(document.getElementById('devTime'), d.time || 'not set yet');
    setText(document.getElementById('fwChip'), d.chip || '--');
    if (d.ip && document.getElementById('wIP'))
      document.getElementById('wIP').textContent = d.ip;

    // Schedules
    if (d.schedules) buildSchedules(d.schedules);

    // Version
    if (d.version){
      var fv  = document.getElementById('fwVer');
      if (fv)  fv.textContent  = d.version;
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