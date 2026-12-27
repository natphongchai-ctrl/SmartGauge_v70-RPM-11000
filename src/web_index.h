// สร้างอัตโนมัติจาก tools/embed_web.py — อย่าแก้ไฟล์นี้ตรง ๆ
#pragma once
#include <pgmspace.h>
static const char INDEX_HTML[] PROGMEM =
R"NATHTML(<!doctype html>
<html lang="th">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no,viewport-fit=cover">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="mobile-web-app-capable" content="yes">
<meta name="theme-color" content="#000000">
<title>NAT Racing</title>
<style>
/* ============================================================
   NAT Racing — Smart Gauge app  (สีตามภาพต้นแบบ)
   ออกแบบที่ความสูง 720 หน่วย แล้วย่อ/ขยายให้พอดีจอด้วย JS (--s)
   ============================================================ */
:root{
  --bg:#000; --ink:#fff; --dim:#9fb0c8; --dim2:#6b7c96;
  --blue:#0a66f0; --blue2:#1f86ff; --blue3:#0169ee; --edge:#0b3f9a; --edge2:#1b6fd8;
  --cyan:#37dbff; --cyan2:#0f9fe3; --green:#2cf53a; --green2:#36f902; --yel:#ffe500; --yel2:#ffd400;
  --org:#fb6737; --red:#ff0314; --red2:#ca0411; --purp:#d608f7; --purp2:#771ab5;
  --panel:#060a11; --panel2:#0b121c; --line:#1a2c47;
  --s:1;
}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
html,body{margin:0;height:100%;background:#000;overflow:hidden;overscroll-behavior:none;
  -webkit-user-select:none;user-select:none;-webkit-touch-callout:none;
  font-family:"Noto Sans Thai","Sarabun",system-ui,-apple-system,"Segoe UI",Roboto,"Helvetica Neue",Arial,sans-serif;color:var(--ink)}
button{font:inherit;color:inherit;background:none;border:0;padding:0;cursor:pointer}
svg{display:block}
#stage{position:fixed;left:0;top:0;width:100vw;height:100vh;height:100dvh;overflow:hidden;background:#000}
#app{position:absolute;left:0;top:0;transform-origin:0 0;height:720px;display:flex;flex-direction:column;gap:8px;
  padding:8px calc(12px + env(safe-area-inset-right) / var(--s)) 10px calc(12px + env(safe-area-inset-left) / var(--s));
  background:radial-gradient(900px 520px at 12% 40%,#031a45 0%,#020a1c 45%,#000 80%),#000}
.num{font-style:italic;font-weight:800;font-variant-numeric:tabular-nums;letter-spacing:.5px}

/* ---------- แถบบน ---------- */
#top{flex:0 0 60px;display:flex;align-items:center;gap:12px;padding:0 14px;border-radius:16px;
  background:linear-gradient(180deg,#0c1320,#05080e);border:1.5px solid var(--edge);box-shadow:0 0 14px #0a4ad055 inset,0 0 10px #0a3ea855}
#btnBack{width:44px;height:44px;display:none;align-items:center;justify-content:center;color:#fff}
#btnBack svg{width:34px;height:34px}
.logo{height:42px;width:auto;flex:0 0 auto}
.ttl{font-size:25px;font-weight:700;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;display:none}
.ttl::before{content:"|";margin:0 10px 0 2px;font-weight:400;color:#fff}
.topR{margin-left:auto;display:none;align-items:center;gap:16px;white-space:nowrap}
body[data-page="home"] #topR-home,body[data-page="afmap"] #topR-af,body[data-page="drive"] #topR-drive{display:flex}
body:not([data-page="home"]) #btnBack,body[data-page="afmap"] #btnBack{display:flex}
body[data-page="home"] #btnBack{display:none}
body:not([data-page="home"]) .ttl{display:block}
.sep{width:2px;height:30px;background:#fff;opacity:.85}
#ecuDot{width:16px;height:16px;border-radius:50%;background:#36f902;box-shadow:0 0 10px #36f902}
#ecuTxt{font-size:21px;font-weight:600;color:#2cf53a}
#topR-home .ico{width:30px;height:30px}
.ic-bt{color:#0a8cff}.ic-gps{color:#0a8cff}
.off{color:#5c6b82!important}
#clock{font-size:24px;font-weight:600}
.gearBtn{width:40px;height:40px;color:#c2cbd9}.gearBtn svg{width:40px;height:40px}
.kline{display:flex;align-items:center;gap:8px;font-size:20px;font-weight:600;color:#e8eefc}
.kline svg{width:28px;height:28px;color:#aab6c9}
.afhead{font-size:25px;font-weight:700}
.afhead b{font-style:italic}
.afhead .y{color:var(--yel)}
.afhead .g{background:linear-gradient(90deg,#ffe500,#5df000);-webkit-background-clip:text;background-clip:text;color:transparent}
.recPill{display:flex;align-items:center;gap:12px;height:46px;padding:0 24px;border-radius:14px;background:#04070d;border:2px solid #cfd8ea;font-size:26px;font-weight:700}
.recPill i{width:24px;height:24px;border-radius:50%;background:#ff1a1a;box-shadow:0 0 12px #ff1a1a}
.recPill.on i{animation:blink 1s steps(2) infinite}
.recPill.idle i{background:#7a1a1a;box-shadow:none}
.stopBtn{height:46px;padding:0 28px;border-radius:14px;background:linear-gradient(180deg,#14337f,#0b1f55);border:2px solid #2f6fe0;font-size:24px;font-weight:700}
@keyframes blink{50%{opacity:.25}}

/* ---------- เนื้อหา / หน้า ---------- */
#views{flex:1;min-height:0;position:relative}
.view{position:absolute;inset:0;display:none}
.view.on{display:block}

/* ---------- แถบเมนูล่าง ---------- */
#nav{flex:0 0 82px;display:flex;gap:2px;padding:6px;border-radius:18px;background:linear-gradient(180deg,#101a28,#080e17);border:1.5px solid #0b3f9a}
.nb{flex:1;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:2px;border-radius:14px;color:#d4dcea;font-size:19px;font-weight:600;position:relative}
.nb svg{width:36px;height:36px}
.nb.on{background:linear-gradient(180deg,#0f7bff,#0a58d8);color:#fff;box-shadow:0 0 18px #0a66f099,0 0 0 1px #6aa8ff88 inset}
.nb[data-go="dtc"] svg{color:#ff3b30}
.nb[data-go="dtc"].on svg{color:#ff3b30;filter:drop-shadow(0 0 4px #fff6)}
.nb .badge{position:absolute;right:26%;top:4px;min-width:22px;height:22px;border-radius:11px;background:#ff1a1a;color:#fff;font-size:14px;line-height:22px;text-align:center;display:none;font-weight:800;padding:0 5px}

/* ---------- ช่องแจ้งเตือน/ข้อความ ---------- */
#alertbar{position:absolute;left:50%;top:76px;transform:translateX(-50%);z-index:30;display:none;gap:10px;flex-direction:column;align-items:center;pointer-events:none}
.alertchip{padding:8px 26px;border-radius:12px;font-size:28px;font-weight:800;color:#fff;background:#c40a1c;border:2px solid #ff6a74;box-shadow:0 0 22px #ff0314aa;animation:pulse .7s infinite alternate}
.alertchip.y{background:#a97a00;border-color:#ffd400;box-shadow:0 0 22px #ffd40099}
.alertchip.p{background:#6a14a8;border-color:#d608f7;box-shadow:0 0 22px #d608f799}
@keyframes pulse{to{transform:scale(1.04);filter:brightness(1.3)}}
#banner{position:absolute;left:50%;bottom:104px;transform:translateX(-50%);z-index:25;display:none;align-items:center;gap:14px;padding:10px 18px;border-radius:14px;background:#0b1424ee;border:1.5px solid #2f6fe0;font-size:19px;max-width:92%;text-align:center}
#banner.show{display:flex}
#banner button{padding:7px 16px;border-radius:10px;background:#0a66f0;font-weight:700}
#toast{position:absolute;left:50%;bottom:110px;transform:translateX(-50%);z-index:40;padding:12px 26px;border-radius:14px;background:#0d1a30f2;border:1.5px solid #2f6fe0;font-size:21px;font-weight:600;opacity:0;pointer-events:none;transition:opacity .25s}
#toast.show{opacity:1}
#modal{position:absolute;inset:0;z-index:50;background:#000b;display:none;align-items:center;justify-content:center}
#modal.show{display:flex}
#modal .box{width:520px;max-width:90%;padding:26px;border-radius:20px;background:#08101c;border:2px solid #2f6fe0;text-align:center}
#modal .msg{font-size:25px;font-weight:600;line-height:1.4;margin-bottom:22px}
#modal .btns{display:flex;gap:16px;justify-content:center}
.btn{min-height:48px;padding:0 26px;border-radius:14px;background:linear-gradient(180deg,#14337f,#0b1f55);border:2px solid #2f6fe0;font-size:21px;font-weight:700;display:inline-flex;align-items:center;justify-content:center;gap:10px}
.btn.red{background:linear-gradient(180deg,#a80c1d,#6a0612);border-color:#ff4a58}
.btn.grn{background:linear-gradient(180deg,#0e7a2a,#07491a);border-color:#2cf53a}
.btn.ghost{background:#0a1018;border-color:#2a3d5c;color:#cfd8ea}
.btn.sm{min-height:40px;padding:0 16px;font-size:18px;border-radius:12px}
.btn svg{width:26px;height:26px}
.btn.dis{opacity:.45;pointer-events:none}

/* ============================================================
   HOME
   ============================================================ */
.home{position:absolute;inset:0;display:grid;grid-template-columns:repeat(24,1fr);grid-template-rows:repe)NATHTML"
R"NATHTML(at(20,1fr);gap:8px 8px}
.tile{position:relative;--c:#37dbff;--c2:#0b3560;--cut:18px;--poly:polygon(var(--cut) 0,calc(100% - var(--cut)) 0,100% var(--cut),100% calc(100% - var(--cut)),calc(100% - var(--cut)) 100%,var(--cut) 100%,0 calc(100% - var(--cut)),0 var(--cut));
  display:flex;flex-direction:column;justify-content:center;padding:6px 16px;min-width:0}
.tile::before,.tile::after{content:"";position:absolute;pointer-events:none;clip-path:var(--poly)}
.tile::before{inset:0;background:linear-gradient(135deg,var(--c),var(--c2) 60%,var(--c))}
.tile::after{inset:2.5px;background:radial-gradient(120% 140% at 30% 0%,#101a2a 0%,#070b12 55%,#030509 100%)}
.tile>*{position:relative;z-index:1}
.tl{display:flex;align-items:center;gap:10px;font-size:23px;font-weight:600;color:#fff;white-space:nowrap}
.tl svg{width:34px;height:34px;flex:0 0 auto}
.tv{display:flex;align-items:baseline;justify-content:center;gap:8px;line-height:1;margin-top:2px}
.tv .num{font-size:54px}
.tv small{font-size:20px;color:#b8c4d8;font-weight:600;font-style:italic}
.c-green{color:var(--green)}.c-yel{color:var(--yel)}.c-cyan{color:#39cdfc}.c-red{color:#ff2a3a}.c-org{color:#ff9a1f}.c-purp{color:var(--purp)}.c-w{color:#fff}.c-dim{color:#6b7c96}
.t-dial{grid-area:1/1/15/11;position:relative}
.t-gps{grid-area:2/12/9/19;--c:#37dbff;--c2:#0b3a6a;--poly:polygon(5% 0,94% 0,100% 12%,100% 88%,94% 100%,5% 100%,0 80%,0 20%);padding:8px 24px}
.t-gps .tl{font-size:28px}
.t-gps .tl svg{width:46px;height:46px;color:#37b8ff}
.t-gps .tv{margin-top:6px}.t-gps .tv .num{font-size:104px}.t-gps .tv small{font-size:28px;align-self:flex-end;margin-bottom:12px;font-style:normal}
.t-af{grid-area:2/19/6/25;--c:#2fb8f0;--c2:#124a78}
.t-tps{grid-area:6/19/11/25;--c:#ffbf00;--c2:#5a4300}
.t-map{grid-area:11/9/16/14;--c:#37dbff;--c2:#0b3a6a}
.t-eot{grid-area:11/14/16/19;--c:#8a1fd0;--c2:#2d0a52}
.t-heat{grid-area:11/19/16/25;--c:#f90419;--c2:#5a0610}
.t-lt{grid-area:16/1/21/6;--c:#36f902;--c2:#0e4a08}
.t-st{grid-area:16/6/21/10;--c:#39cdfc;--c2:#0b3a6a}
.t-spk{grid-area:16/10/21/15;--c:#ffdd01;--c2:#5a4d00}
.t-inj{grid-area:16/15/21/20;--c:#fb6737;--c2:#5a2210}
.t-mode{grid-area:16/20/21/25;--c:#771ab5;--c2:#2a0a48}
.tile.flash::before{animation:edgeflash .6s infinite alternate}
@keyframes edgeflash{to{filter:brightness(2.2) saturate(1.4)}}
.t-dial svg{position:absolute;left:0;top:0;width:100%;height:100%}
.t-dial .ctr{position:absolute;left:0;right:0;top:51%;display:flex;flex-direction:column;align-items:center;transform:translateY(-8%);pointer-events:none}
.t-dial .rpmv{font-size:60px;line-height:1;text-shadow:0 0 18px #0008}
.t-dial .rpml{font-size:32px;font-weight:800;font-style:italic;color:var(--red);line-height:1;margin-top:4px}
.wot{margin-top:8px;padding:3px 26px 3px 22px;background:linear-gradient(180deg,#e0061c,#a30010);transform:skewX(-18deg);border:1px solid #ff6a74;font-size:27px;font-weight:800;font-style:italic;letter-spacing:1px;visibility:hidden}
.wot span{display:inline-block;transform:skewX(18deg)}
.wot.on{visibility:visible}

/* ============================================================
   AF MAP
   ============================================================ */
.split{position:absolute;inset:0;display:flex;gap:8px}
.side{flex:0 0 150px;display:flex;flex-direction:column;gap:2px;padding:8px 6px;border-radius:16px;background:linear-gradient(180deg,#0a111c,#04070c);border:1.5px solid #123a80;overflow:auto}
.sb{min-height:62px;padding:0 12px;border-radius:12px;display:flex;align-items:center;font-size:21px;font-weight:700;text-align:left;color:#e8eefc;line-height:1.15}
.sb.on{background:linear-gradient(180deg,#2f8dff,#0a63f5);color:#fff;box-shadow:0 0 14px #0a66f088}
.side .sp{flex:1}
.side .mini{display:flex;flex-direction:column;gap:6px;padding:4px 2px}
.chips{display:flex;gap:4px}
.chip{flex:1;height:36px;border-radius:9px;background:#0a1220;border:1.5px solid #213a63;font-size:16px;font-weight:700;color:#cfd8ea}
.chip.on{background:#0a63f5;border-color:#6aa8ff;color:#fff}
.main{flex:1;min-width:0;position:relative;display:flex;flex-direction:column}
.afwrap{flex:1;min-height:0;display:grid;border-radius:14px;overflow:auto;-webkit-overflow-scrolling:touch;align-content:start;border:1.5px solid #1d2f4d;background:#04070c;gap:0}
.afc{position:relative;display:flex;align-items:center;justify-content:center;border:1px solid #0b1626;font-weight:800;font-size:24px;color:#0a0a0a;
  background:var(--cc);background-image:linear-gradient(180deg,#fff3,#0003)}
.afc.empty{background:#0a1018;color:#33425a;font-weight:600;background-image:none}
.afc.cur{outline:3px solid #fff;outline-offset:-3px;z-index:2;box-shadow:0 0 16px #fff8;animation:curpulse 1s infinite alternate}
@keyframes curpulse{to{outline-color:#000}}
.afh{display:flex;align-items:center;justify-content:center;background:linear-gradient(180deg,#0c1320,#05080d);border:1px solid #1d2f4d;color:#fff;font-weight:700;font-size:23px}
.afh{position:sticky;top:0;z-index:3}.afh.rr{top:auto;left:0;z-index:2;background:#070b12}.afh.corner{position:sticky;top:0;left:0;z-index:5;font-size:17px}
.afh.corner::before{content:"";position:absolute;inset:0;background:linear-gradient(to top right,transparent calc(50% - 1px),#c9d3e6 50%,transparent calc(50% + 1px))}
.afh.corner span{position:absolute;font-size:17px}
.afh.corner .a{right:8px;top:6px}.afh.corner .b{left:8px;bottom:6px}
.afh.rr{justify-content:flex-start;padding-left:18px;font-size:23px}
.chartBox{flex:1;min-height:0;position:relative;border-radius:14px;border:1.5px solid #1d2f4d;background:#04070c;overflow:hidden}
.chartBox canvas{position:absolute;inset:0;width:100%;height:100%}
.pickrow{display:flex;gap:6px;padding:6px 8px;flex-wrap:nowrap;overflow-x:auto;position:absolute;left:0;right:0;top:0;z-index:3}
.pickrow .chip{flex:0 0 auto;min-width:72px;padding:0 10px}
.afnote{font-size:16px;color:#9fb0c8;margin-top:6px;display:flex;gap:16px;align-items:center;flex-wrap:wrap}
.legend{display:flex;gap:18px;align-items:center}
.legend i{display:inline-block;width:20px;height:6px;border-radius:3px;margin-right:6px;vertical-align:middle}

/* ============================================================
   DTC
   ============================================================ */
.dtcmain{flex:1;min-width:0;display:flex;flex-direction:column;gap:8px;min-height:0}
.box{border-radius:14px;background:linear-gradient(180deg,#0a111c,#05080e);border:1.5px solid #1b3a6e;padding:12px 18px}
.dtctop{display:flex;align-items:center;gap:16px}
.dtcalert{display:flex;align-items:center;gap:12px;font-size:28px;font-weight:700;color:#ff2a2a}
.dtcalert svg{width:38px;height:38px}
.dtcalert.ok{color:#32e24b}
.dtcbtns{margin-left:auto;display:flex;gap:10px}
.dtclist{margin-top:6px;max-height:210px;overflow:auto}
.dtcrow{display:flex;align-items:center;gap:22px;padding:8px 0}
.dtcrow+.dtcrow{border-top:1px solid #16263f}
.dtccode{font-size:56px;color:var(--yel2);min-width:190px}
.dtcvl{width:2px;align-self:stretch;background:#fff4}
.dtcdesc{font-size:25px;font-weight:600;line-height:1.25}
.dtcdesc small{display:block;font-size:18px;color:#9fb0c8;font-weight:500}
.rt{flex:1;min-height:0;display:flex;flex-direction:column}
.rt h4{margin:0 0 8px;font-size:25px;font-weight:700;display:flex;align-items:center;gap:10px}
.rt h4 svg{width:32px;height:32px;color:#32e24b}
.rtgrid{flex:1;display:grid;grid-template-columns:1fr 1fr;gap:10px;min-height:0}
.rtcard{border-radius:12px;border:1.5px solid #1b3a6e;background:#050a12;padding:10px 18px;display:flex;flex-direction:column;justify-content:space-around}
.rtrow{display:flex;align-items:baseline;justify-content:space-between;font-size:25px;font-weight:600}
.rtrow .num{font-size:35px;color:var(--green)}
.rtrow small{font-size:22px;color:#cfe;font-style:italic;margin-left:6px;font-weight:700}
.rtrow .num.bad{color:#ff3b3b}.rtrow .num.warn{color:#ffd400}.rtrow .num.dim{color:#5c6b82}

/* ---------- Sensors ---------- */
.sgrid{position:absolute;inset:0;overflow:auto;display:grid;grid-template-colum)NATHTML"
R"NATHTML(ns:repeat(4,1fr);grid-auto-rows:max-content;gap:10px;align-content:start;padding-bottom:4px}
.scard{min-height:120px;border-radius:14px;border:1.5px solid #1b3a6e;background:linear-gradient(180deg,#0a111c,#05080e);padding:10px 14px;display:flex;flex-direction:column;justify-content:space-between;position:relative;overflow:hidden}
.scard .k{font-size:20px;color:#b8c4d8;font-weight:600}
.scard .v{font-size:44px;line-height:1.1}
.scard .v small{font-size:19px;color:#b8c4d8;margin-left:6px;font-style:italic}
.scard .bar{height:7px;border-radius:4px;background:#122035;overflow:hidden}
.scard .bar i{display:block;height:100%;width:0;background:var(--green);transition:width .15s}
.shead{grid-column:1/-1;font-size:22px;font-weight:700;color:#8fb6ff;padding:4px 4px 0}
.sinfo{grid-column:1/-1}

/* ============================================================
   DRIVE (ไล่รถ)
   ============================================================ */
.tabs{display:flex;gap:10px;margin-bottom:8px}
.tabb{height:50px;padding:0 24px;border-radius:12px;font-size:24px;font-weight:700;background:#0a1220;border:1.5px solid #1d2f4d;color:#e8eefc}
.tabb.on{background:linear-gradient(180deg,#2f8dff,#0a63f5);border-color:#6aa8ff;color:#fff;box-shadow:0 0 12px #0a66f088}
.drv{position:absolute;inset:0;display:flex;flex-direction:column}
.drvbody{flex:1;min-height:0;display:none}
.drvbody.on{display:flex;gap:8px}
.stats{flex:0 0 220px;display:flex;flex-direction:column;gap:0;border-radius:14px;border:1.5px solid #1b3a6e;background:linear-gradient(180deg,#0a111c,#05080e);overflow:hidden}
.stat{flex:1;display:flex;align-items:center;gap:12px;padding:6px 14px;min-height:0}
.stat+.stat{border-top:1px solid #16263f}
.stat svg{width:50px;height:50px;flex:0 0 auto}
.stat .l{font-size:19px;color:#e8eefc;font-weight:600}
.stat .v{font-size:32px;line-height:1.1}
.stat .v small{font-size:19px;font-style:normal;font-weight:700;margin-left:4px}
.sumwrap{flex:1;min-width:0;overflow:auto;display:flex;flex-direction:column;gap:10px;padding-right:4px}
.sumcard{display:flex;gap:16px;align-items:flex-start;border-radius:14px;border:1.5px solid #1b3a6e;background:linear-gradient(180deg,#0a111c,#05080e);padding:12px 18px}
.sumcard .dot{flex:0 0 14px;height:14px;border-radius:50%;margin-top:9px;background:var(--green);box-shadow:0 0 10px currentColor}
.sumcard.warn .dot{background:var(--yel2)}.sumcard.bad .dot{background:#ff2a3a}.sumcard.info .dot{background:#39cdfc}
.sumcard h5{margin:0;font-size:24px}
.sumcard p{margin:4px 0 0;font-size:20px;color:#c4d0e4;line-height:1.35}
.sessions{border-radius:14px;border:1.5px solid #1b3a6e;background:linear-gradient(180deg,#0a111c,#05080e);padding:12px 18px}
.sessions h5{margin:0 0 8px;font-size:23px}
.srow{display:flex;align-items:center;gap:12px;padding:8px 0;font-size:20px}
.srow+.srow{border-top:1px solid #16263f}
.srow .grow{flex:1;min-width:0}
.srow small{display:block;color:#9fb0c8;font-size:17px}
.tgl{display:flex;gap:8px;flex-wrap:wrap;position:absolute;left:8px;top:8px;z-index:3}

/* ============================================================
   SETTINGS
   ============================================================ */
.slist{position:absolute;inset:0;display:flex;flex-direction:column;gap:8px;overflow:auto}
.srowbtn{flex:1;min-height:76px;display:flex;align-items:center;gap:18px;padding:0 22px 0 18px;border-radius:16px;background:linear-gradient(180deg,#0b121d,#06090f);border:1.5px solid #1b3a6e;text-align:left}
.srowbtn .ic{flex:0 0 50px;height:50px;display:flex;align-items:center;justify-content:center;border-right:2px solid #22344f;padding-right:18px;margin-right:2px;width:68px}
.srowbtn .ic svg{width:44px;height:44px}
.srowbtn .t{flex:1;font-size:26px;font-weight:700}
.srowbtn .ch svg{width:30px;height:30px;color:#c2cbd9}
.opts{position:absolute;inset:0;overflow:auto;display:flex;flex-direction:column;gap:8px;padding-bottom:6px}
.opt{display:flex;align-items:center;gap:16px;padding:12px 20px;border-radius:14px;background:linear-gradient(180deg,#0b121d,#06090f);border:1.5px solid #1b3a6e;min-height:68px}
.opt .t{flex:1;font-size:23px;font-weight:700;line-height:1.25}
.opt .t small{display:block;font-size:17px;color:#9fb0c8;font-weight:500}
.opt .r{display:flex;align-items:center;gap:10px}
.opt .val{font-size:26px;min-width:90px;text-align:center;color:var(--yel2)}
.opt input[type=text]{width:240px;height:46px;border-radius:10px;border:1.5px solid #2a4a7c;background:#02050a;color:#fff;font-size:22px;padding:0 12px;-webkit-user-select:text;user-select:text}
.opt input[type=range]{width:300px;height:30px;accent-color:#2f8dff}
.sw{position:relative;width:76px;height:42px;border-radius:21px;background:#1a2538;border:2px solid #34507f;transition:background .2s}
.sw::after{content:"";position:absolute;left:3px;top:3px;width:32px;height:32px;border-radius:50%;background:#cfd8ea;transition:transform .2s}
.sw.on{background:#0a63f5;border-color:#6aa8ff}.sw.on::after{transform:translateX(34px);background:#fff}
.stepbtn{width:50px;height:46px;border-radius:12px;background:#0a1220;border:1.5px solid #2a4a7c;font-size:28px;font-weight:700}
.seg{display:flex;gap:6px;flex-wrap:wrap;justify-content:flex-end}
.seg button{min-height:44px;padding:0 18px;border-radius:12px;background:#0a1220;border:1.5px solid #213a63;font-size:20px;font-weight:700;color:#cfd8ea}
.seg button.on{background:#0a63f5;border-color:#6aa8ff;color:#fff}
.kv{display:flex;justify-content:space-between;gap:20px;font-size:22px;padding:8px 0}
.kv+.kv{border-top:1px solid #16263f}
.kv b{color:var(--yel2);font-weight:700;text-align:right}
.sub-h{font-size:21px;color:#8fb6ff;font-weight:700;padding:6px 6px 0}
.about{display:flex;flex-direction:column;align-items:center;padding:16px;gap:6px}
.about .logo{height:70px}
.note{font-size:17px;color:#9fb0c8;padding:2px 8px;line-height:1.4}

/* ---- แฟลช ECU ในแอป ---- */
#fpPane{gap:10px}
.fpcard{background:linear-gradient(180deg,#0b121d,#06090f);border:1.5px solid #1b3a6e;border-radius:14px;padding:14px 18px}
.fpcard h3{margin:0 0 8px;font-size:20px;color:#18e0ff;letter-spacing:.5px}
.fpsub{color:#9fb0c8;font-size:17px;margin:4px 0}
.fpfile{display:block;text-align:center;border:2px dashed #2a4a7c;border-radius:12px;padding:16px;color:#18e0ff;font-size:21px;font-weight:700}
.fpwarn{color:#ff9a1f;font-size:17px;line-height:1.4;margin-bottom:6px}
.fpchk{display:flex;gap:12px;align-items:flex-start;padding:7px 0;font-size:19px}.fpchk input{width:26px;height:26px;flex:none}
.sdrow{border:1.5px solid #1b3a6e;border-radius:12px;padding:10px 12px;margin:8px 0;background:#070d16}
.sdrow.cur{border-color:#18e0ff}
.sdrow .sdn{font-size:19px;font-weight:700;word-break:break-all;white-space:pre-wrap}.sdrow .sds{color:#9fb0c8;font-size:16px;margin-top:2px}
.sdrow .fpbtns{margin-top:8px}.sdrow .btn{padding:8px 4px;font-size:16px}
.fpbtns{display:flex;gap:10px;margin-top:10px}.fpbtns .btn{flex:1}.btn:disabled{opacity:.35}
.fpbar{height:22px;border-radius:11px;background:#02050a;border:1.5px solid #2a4a7c;overflow:hidden;margin:8px 0}
.fpbar i{display:block;height:100%;width:0;background:linear-gradient(90deg,#0a7cff,#18e0ff 60%,#2bf25a);transition:width .25s}
.fppct{font-size:56px;font-weight:800;line-height:1}.fppct small{font-size:24px;color:#9fb0c8}
.fptop{display:flex;justify-content:space-between;align-items:center}
.fpchip{padding:3px 12px;border-radius:99px;font-size:15px;font-weight:700;background:#1a2638;color:#9fb0c8}
.fpchip.prep,.fpchip.erase,.fpchip.finish{background:#4a3a05;color:#ffe500}.fpchip.write{background:#073a52;color:#18e0ff}
.fpchip.done{background:#0b3d1a;color:#2bf25a}.fpchip.error,.fpchip.abort{background:#4a0b14;color:#ff3045}
.fprow{display:flex;justify-content:space-between;gap:10px;padding:5px 0;border-bottom:1px dashed #1b283b;font-size:19px}
.fprow span{color:#9fb0c8}.fprow b{font-variant-numeric:tabular-nums}
.fpmsg{margin-top:8px;padding:9px 12px;border-radius:10px;background:#02050a;border:1.5px solid #2a4a7c;font-size:18px}
.fpmsg.err{b)NATHTML"
R"NATHTML(order-color:#ff3045;color:#ffb4bc}.fpmsg.okk{border-color:#2bf25a;color:#b8ffcb}
.fplog{max-height:110px;overflow:auto;font-size:14px;color:#9fb0c8;font-family:ui-monospace,Menlo,monospace;white-space:pre-wrap;margin-top:8px}
.lgcv{display:block;height:34vh;max-width:100%;aspect-ratio:4/3;margin:8px auto;border:1.5px solid #2a4a7c;border-radius:10px;background:#000}
.lgopt{display:flex;justify-content:space-between;align-items:center;gap:12px;padding:6px 0;font-size:19px}.lgopt>span{color:#9fb0c8;flex:1}
.hide{display:none!important}

/* ---- สีหน้าจอเกจ (ธีม) ---- */
#thPane{gap:10px}
.thChips{display:flex;flex-wrap:wrap;gap:8px;padding:0 4px}
.thChips button{min-height:44px;padding:0 16px;border-radius:12px;background:#0a1018;border:2px solid #2a3d5c;font-size:19px;font-weight:700;color:#cfd8ea}
.thChips button.on{border-color:#2cf53a;color:#fff}
.thRow{min-height:64px}
.thRow .t small{display:block;font-size:15px;font-weight:400;color:#8fa0bd;margin-top:2px}
.thSw{display:flex;gap:4px}.thSw i{width:18px;height:18px;border-radius:4px;border:1px solid #3a4a66;display:block}
.thMini{width:260px;max-width:100%;margin:2px auto;border:3px solid;border-radius:10px;padding:6px;box-sizing:border-box}
.thBar{display:flex;justify-content:space-between;border:1px solid;padding:2px 6px;font-size:13px;margin-bottom:6px}
.thGrid{display:grid;grid-template-columns:1fr 1fr;gap:6px}
.thTile{border:2px solid;padding:3px 6px;display:flex;flex-direction:column}
.thTile i{font-size:12px;font-style:normal}.thTile b{font-size:24px;line-height:1.1}
.thPick{display:grid;grid-template-columns:repeat(auto-fit,minmax(230px,1fr));gap:6px 14px;padding:0 4px}
.thPick label{display:flex;align-items:center;justify-content:space-between;gap:8px;padding:6px 4px;border-bottom:1px solid #1b2b44;font-size:19px}
.thPick input[type=color]{width:56px;height:38px;padding:0;border:2px solid #2a3d5c;border-radius:8px;background:none}
.thBtns{display:flex;gap:10px;justify-content:center;padding:6px 0 10px}
.thBack{align-self:flex-start;margin-left:4px}

/* ============================================================
   หน้า R1–R3
   ============================================================ */
:root{--rbg:#0a0a0a;--rchk:#ffffff0b;--rtx:#fff;--rtx2:#aeb4c0;--rlbl:#ffe500;--rline:#4b4f57;--ring:#f4f4f4;--rin:#1b1b1d;--rtop:#0d0f14;--rcard:#00000099;--rcardl:#7d838e;--rico:#aeb4c0;--r3o:#ffffff;--r3i:#c8fff0}
body.day{--rbg:#e7ecf3;--rchk:#8fa0ba2e;--rtx:#0b1626;--rtx2:#46566f;--rlbl:#a87000;--rline:#9aa7ba;--ring:#ffffff;--rin:#d3d9e2;--rtop:#f7f9fc;--rcard:#ffffffcc;--rcardl:#7b879b;--rico:#46566f;--r3o:#ffffff;--r3i:#0a3c8a}
.sb small{display:block;font-size:15px;font-weight:500;color:#9fb0c8;margin-top:1px}
.sb.on small{color:#dbe8ff}
.rwrap{flex:1;min-height:0;border-radius:14px;overflow:hidden;border:1.5px solid #1d2f4d;background-color:var(--rbg);background-image:conic-gradient(var(--rchk) 25%,transparent 0 50%,var(--rchk) 0 75%,transparent 0);background-size:36px 36px;display:flex;align-items:center;justify-content:center}
.rsvg{display:none;width:100%;height:100%}
.rsvg.on{display:block}
.rsvg text{font-family:"Noto Sans Thai","Sarabun",system-ui,-apple-system,"Segoe UI",Roboto,Arial,sans-serif;font-variant-numeric:tabular-nums}
.rn{font-style:normal;font-weight:800}
.rt{font-weight:700}
.rTx{fill:var(--rtx)}.rTx2{fill:var(--rtx2)}.rLbl{fill:var(--rlbl)}.rTxF{fill:var(--rtx)}
.rLine{fill:var(--rline)}
.r1Ring{fill:var(--ring)}.r1In{fill:var(--rin)}.r1Num{fill:#16161a}
.r2Top{fill:var(--rtop)}
.rCard{fill:var(--rcard);stroke:var(--rcardl);stroke-width:1}
.rIco{stroke:var(--rico)}
.g2I{font-style:italic}.g2L{fill:var(--rtx2)}.g2Red{fill:#ff4a2a}
.g2Card{fill:var(--rcard);stroke:var(--rcardl);stroke-width:1.2}
.g2Face{fill:var(--g2face);stroke:var(--rcardl)}
:root{--g2face:#000;--g2off:#2a2e35;--g2offr:#6e1712}
body.day{--g2face:#fff;--g2off:#cfd4dd;--g2offr:#f4b4ad}
.r3PtrO{stroke:var(--r3o)}.r3PtrI{stroke:var(--r3i)}
body.day .r3PtrO{stroke-width:6}

/* ============================================================
   โหมดกลางวัน (body.day) — แอปทั้งหมด
   ============================================================ */
.srowbtn .t small{display:block;font-size:17px;font-weight:500;color:#9fb0c8;margin-top:2px}
body.day{--ink:#0b1626;--dim:#46566f;--dim2:#6b7c96;--panel:#ffffff;--panel2:#eef2f8;--line:#c4cfe0;color:var(--ink)}
body.day,body.day html,body.day #stage{background:#e9eef6}
html:has(body.day){background:#e9eef6}
body.day #app{background:radial-gradient(900px 520px at 12% 40%,#ffffff 0%,#eef3fb 55%,#dce5f2 100%),#e9eef6}
body.day #top{background:linear-gradient(180deg,#ffffff,#eaf0f9);border-color:#8fb0e6;box-shadow:0 1px 8px #1c4fa026}
body.day .ttl,body.day .ttl::before,body.day #btnBack,body.day .kline{color:#0b1626}
body.day .kline svg{color:#46566f}
body.day .sep{background:#0b1626}
body.day .gearBtn{color:#3a4a66}
body.day #ecuTxt{filter:brightness(.7)}
body.day .afhead .y{color:#a87c00}
body.day .afhead .g{background:linear-gradient(90deg,#b08400,#0a9a1c);-webkit-background-clip:text;background-clip:text}
body.day .recPill{background:#fff;border-color:#8a99b2;color:#0b1626}
body.day #nav{background:linear-gradient(180deg,#ffffff,#e8eef8);border-color:#8fb0e6}
body.day .nb{color:#28405f}
body.day .nb.on{color:#fff}
body.day .nb[data-go="dtc"].on svg{filter:none}
body.day .btn{color:#fff}
body.day .btn.ghost{background:#fff;border-color:#9fb3d4;color:#27364f}
body.day #toast{background:#fffffff2;color:#0b1626;border-color:#2f6fe0}
body.day #banner{background:#fffffff0;color:#0b1626}
body.day #modal{background:#0b162680}
body.day #modal .box{background:#fff;border-color:#2f6fe0;color:#0b1626}
/* HOME */
body.day .tile::after{background:radial-gradient(120% 140% at 30% 0%,#ffffff 0%,#f1f5fb 55%,#e2eaf5 100%)}
body.day .tl,body.day .c-w{color:#0b1626}
body.day .tv small{color:#46566f}
body.day .c-yel{color:#a87c00}body.day .c-green{color:#0b9a22}body.day .c-cyan{color:#0a86b8}body.day .c-org{color:#cc6a00}body.day .c-red{color:#d60f22}
body.day #dialSvg text{fill:#0b1626}
body.day #dialSvg line{stroke:#0b1626}
body.day #dialSvg path[stroke="#06101f"]{stroke:#cfd9e8}
body.day .t-dial .rpmv{color:#0b1626;text-shadow:none}
/* กล่อง / การ์ด */
body.day .side{background:linear-gradient(180deg,#ffffff,#eef2f8);border-color:#a9c0e6}
body.day .sb{color:#17263f}body.day .sb.on{color:#fff}
body.day .chip{background:#fff;border-color:#a9bbd6;color:#27364f}body.day .chip.on{background:#0a63f5;border-color:#6aa8ff;color:#fff}
body.day .afwrap,body.day .chartBox{background:#fff;border-color:#a9c0e6}
body.day .rwrap{border-color:#a9c0e6}
body.day .afh{background:linear-gradient(180deg,#f3f6fb,#e1e8f3);border-color:#c4cfe0;color:#0b1626}
body.day .afh.rr{background:#eef2f8}
body.day .afh.corner::before{background:linear-gradient(to top right,transparent calc(50% - 1px),#5a6b86 50%,transparent calc(50% + 1px))}
body.day .afc{border-color:#ffffff88}
body.day .afc.empty{background:#e3e9f3;color:#8190a8}
body.day .afc.cur{outline-color:#0b1626}
body.day .afnote,body.day .note,body.day .fpsub{color:#46566f}
body.day .box,body.day .scard,body.day .sumcard,body.day .sessions,body.day .rtcard,body.day .stats,body.day .fpcard,body.day .opt,body.day .srowbtn{background:linear-gradient(180deg,#ffffff,#f0f4fa);border-color:#a9c0e6;color:#0b1626}
body.day .dtcalert{color:#d60f22}body.day .dtcalert.ok{color:#0b9a22}
body.day .dtccode{color:#a87c00}
body.day .dtcdesc small,body.day .stat .l,body.day .scard .k,body.day .scard .v small,body.day .opt .t small,body.day .srowbtn .t small,body.day .srow small{color:#46566f}
body.day .stat .l{color:#27364f}
body.day .dtcrow+.dtcrow,body.day .kv+.kv,body.day .stat+.stat,body.day .srow+.srow{border-color:#d3dcea}
body.day .rtrow small{color:#46566f}
body.day .rtrow .num{color:#0b9a22}
body.day .sumcard p{color:#34445f}
body.day .shead,body.day .sub-h{color:#1b57c4}
body.day .scard .bar{background:#dbe4f1}
body.day .kv b,body.day .opt .val{color:#a87c00}
body.day .)NATHTML"
R"NATHTML(srowbtn .ic{border-color:#c4cfe0}
body.day .srowbtn .ch svg{color:#5a6b86}
body.day .stepbtn,body.day .seg button{background:#fff;border-color:#a9bbd6;color:#27364f}
body.day .seg button.on{background:#0a63f5;border-color:#6aa8ff;color:#fff}
body.day .opt input[type=text]{background:#fff;color:#0b1626;border-color:#9fb3d4}
body.day .sw{background:#cdd7e6;border-color:#9fb3d4}body.day .sw.on{background:#0a63f5;border-color:#6aa8ff}
body.day .tabb{background:#fff;border-color:#a9bbd6;color:#27364f}body.day .tabb.on{background:linear-gradient(180deg,#2f8dff,#0a63f5);color:#fff;border-color:#6aa8ff}
body.day .fpfile{border-color:#9fb3d4;color:#0a63c0}
body.day .fpcard h3{color:#0a63c0}
body.day .fpbar,body.day .fpmsg{background:#eef2f8;border-color:#9fb3d4;color:#0b1626}
body.day .fprow{border-color:#d3dcea}body.day .fprow span,body.day .fplog{color:#46566f}
body.day .sdrow{background:#fff;border-color:#9fb3d4}body.day .sdrow .sds{color:#46566f}
body.day .fpchip{background:#e3e9f3;color:#46566f}
body.day .thChips button{background:#fff;border-color:#a9bbd6;color:#27364f}
body.day .thRow .t small{color:#5a6b86}
body.day .thPick label{border-color:#d3dcea}
body.day .lgcv{border-color:#9fb3d4}
body.day .alertchip{color:#fff}
body.day .logo text:first-of-type{fill:#0b1626;stroke:#fff}
body.day .sb small{color:#5a6b86}body.day .sb.on small{color:#e3eeff}

/* เปลี่ยนชื่อ/รหัส Wi-Fi ของเกจ */
.wlf{display:flex;flex-direction:column;gap:4px;margin:8px 0}.wlf label{color:#9fb0c8;font-size:17px}
.wlf input{width:100%;height:46px;border-radius:10px;border:1.5px solid #2a4a7c;background:#02050a;color:#fff;font-size:22px;padding:0 12px;-webkit-user-select:text;user-select:text;box-sizing:border-box}
body.day .wlf label{color:#46566f}body.day .wlf input{background:#fff;color:#0b1626;border-color:#9fb3d4}

/* ============================================================
   MAX บนหน้า Home + หน้า GPS (ใหม่)
   ============================================================ */
.t-gps{padding:6px 24px 8px}
.t-gps .tl{font-size:28px}.t-gps .tl svg{width:38px;height:38px}
.t-gps .tv{margin-top:0}.t-gps .tv .num{font-size:92px;line-height:.95}.t-gps .tv small{margin-bottom:8px}
.tmax{display:flex;align-items:baseline;justify-content:center;gap:12px;margin-top:6px;padding-top:6px;border-top:1px solid #ffffff22;line-height:1}
.tmax .ml{font-size:27px;font-weight:700;color:#9aa8c0}
.tmax .num{font-size:50px}
.tmax small{font-size:22px;color:#9aa8c0;font-weight:600}
.nb .newb{position:absolute;right:14%;top:-2px;padding:1px 8px;border-radius:7px;background:#ff6a2a;color:#fff;font-size:14px;font-weight:800;line-height:19px}
body[data-page="gps"] #top{display:none}
.gpsv{position:absolute;inset:0;display:flex;flex-direction:column;gap:8px}
.gphd{flex:0 0 44px;display:flex;align-items:center;gap:16px;padding-left:2px}
.gphd h2{margin:0;font-size:34px;font-weight:800}
.gppill{display:flex;align-items:center;gap:10px;height:42px;padding:0 20px;border-radius:14px;font-size:24px;font-weight:700;background:#0a2410;border:1.5px solid #1c7a2c;color:#7dffa0}
.gppill i{width:14px;height:14px;border-radius:50%;background:#2cf53a;box-shadow:0 0 10px #2cf53a}
.gppill.wait{background:#2a2204;border-color:#8a6a00;color:#ffd400}.gppill.wait i{background:#ffd400;box-shadow:0 0 10px #ffd400}
.gppill.bad{background:#2a0a0e;border-color:#8a1a26;color:#ff6a74}.gppill.bad i{background:#ff3b3b;box-shadow:0 0 10px #ff3b3b}
.gpgrid{flex:1;min-height:0;display:grid;grid-template-columns:560px 1fr 1fr;grid-template-rows:1fr 1fr;gap:12px}
.gcard{border-radius:16px;border:1.5px solid #17335f;background:linear-gradient(180deg,#0a111c,#05080e);padding:14px 18px;display:flex;flex-direction:column;min-height:0;min-width:0}
.gch{display:flex;align-items:center;justify-content:space-between}
.gch h3{margin:0;font-size:24px;font-weight:700;color:#ffd400}
.gtag{padding:4px 14px;border-radius:10px;background:#143a7a;color:#bcd8ff;font-size:19px;font-weight:700}
.gmain{grid-row:1/3}
.gbig{display:flex;align-items:baseline;gap:12px;line-height:1;margin-top:6px}
.gbig .num{font-size:150px;line-height:.95}.gbig small{font-size:32px;color:#9fb0c8;font-weight:600}
.gstats{display:grid;grid-template-columns:repeat(4,1fr);gap:8px;margin-top:10px}
.gst{border:1.5px solid #1d2f4d;border-radius:12px;padding:6px 10px;background:#060b13}
.gst .l{font-size:17px;color:#9fb0c8}.gst .v{white-space:nowrap}.gst .v .num{font-size:32px}.gst .v small{font-size:15px;color:#9fb0c8;margin-left:4px;font-weight:600}
.gl{font-size:17px;color:#6b7c96;margin-top:auto;padding-top:8px}
.ggraph{width:100%;height:130px;margin-top:4px}
.gsats{display:grid;grid-template-columns:repeat(6,1fr);gap:10px;margin:14px 0 auto}
.gsats i{height:36px;border-radius:8px;background:#0a1220;border:1.5px solid #162338}
.gsats i.on{background:linear-gradient(180deg,#3bff48,#0fa925);border-color:#5dff6a;box-shadow:0 0 8px #2cf53a66}
.gchips{display:flex;gap:8px}
.gchip{flex:1;text-align:center;padding:6px 4px;border-radius:9px;font-size:17px;font-weight:600;background:#0a1220;border:1.5px solid #213a63;color:#6b7c96}
.gchip.on{background:#082a10;border-color:#1f9a35;color:#7dffa0}.gchip.on::after{content:" ✓"}
.gseg{display:flex;gap:6px;margin-top:10px}
.gseg button{flex:1;height:46px;border-radius:10px;background:#0a1220;border:1.5px solid #213a63;font-size:20px;font-weight:700;color:#e8eefc}
.gseg button.on{background:linear-gradient(180deg,#2f8dff,#0a63f5);border-color:#6aa8ff;color:#fff}
.gnote{font-size:17px;color:#9fb0c8;margin-top:8px}
.greset{margin-top:auto;height:50px;border-radius:12px;background:#2a0a10;border:1.5px solid #8a1a26;color:#ff7a86;font-size:22px;font-weight:700}
.grow2{display:flex;align-items:center;justify-content:space-between;gap:12px;padding:9px 0;font-size:21px;color:#9fb0c8}
.grow2+.grow2{border-top:1px solid #16263f}
.grow2 b{font-size:24px;font-weight:700;color:#2cf53a;white-space:nowrap}.grow2 b.w{color:#fff}
.grow2 .gv{white-space:nowrap}.grow2 .gv .num{font-size:34px;color:#fff}.grow2 .gv small{font-size:15px;color:#9fb0c8;margin-left:4px;font-weight:600}
.gbadge{padding:2px 12px;border-radius:8px;font-size:17px;font-weight:700;background:#1a2638;color:#9fb0c8}.gbadge.on{background:#0b3d1a;color:#2bf25a}
body.day .gcard{background:linear-gradient(180deg,#ffffff,#f0f4fa);border-color:#a9c0e6;color:#0b1626}
body.day .gch h3{color:#a87c00}body.day .gst{background:#fff;border-color:#c4cfe0}
body.day .gst .l,body.day .gnote,body.day .grow2,body.day .gbig small,body.day .gst .v small,body.day .grow2 .gv small{color:#46566f}
body.day .grow2 .gv .num,body.day .grow2 b.w{color:#0b1626}body.day .grow2+.grow2{border-color:#d3dcea}
body.day .gsats i,body.day .gchip,body.day .gseg button{background:#fff;border-color:#a9bbd6;color:#27364f}
body.day .gsats i.on{background:#2cc23c;border-color:#1f9a35}body.day .gchip.on{background:#d9f5de;color:#0b7a22;border-color:#1f9a35}
body.day .gseg button.on{background:#0a63f5;color:#fff;border-color:#6aa8ff}
body.day .tmax{border-color:#0b162622}body.day .tmax .ml,body.day .tmax small{color:#46566f}
body.day .gppill{background:#d9f5de;color:#0b7a22}body.day .gtag{background:#dbe8ff;color:#1b57c4}
body.day .gbadge{background:#e3e9f3;color:#46566f}body.day .gbadge.on{background:#d9f5de;color:#0b7a22}

/* เต็มจอ (แตะ 2 ครั้ง) */
body.fs #top,body.fs #nav{display:none!important}
body.fs #app{gap:0;padding-top:6px;padding-bottom:6px}
body.fs #alertbar{top:12px}
body.fs #toast,body.fs #banner{bottom:24px}

/* ---- หน้า R4–R11 (ผืนผ้าใบ 1280x960) ---- */
:root{--ztrack:#373739;--zring:#f4f4f4;--zin:#1b1b1d;--ztick:#0a0a0a;--zcardf:#000000b8;--zcards:#787878}
body.day{--ztrack:#c8ced8;--zring:#303642;--zin:#eceff6;--ztick:#d6dae2;--zcardf:#ffffffcc;--zcards:#5a606c}
.zsvg text{font-family:"Noto Sans Thai","Sarabun",system-ui,-apple-system,"Segoe UI",Roboto,Arial,sans-serif;font-variant-numeric:tabular-nums}
.zn{fill:var(--rtx);font-style:normal;font-weight:800}.zu{fill:var(--rtx);font-style:normal;font-weight:800}
.zl)NATHTML"
R"NATHTML({font-weight:700}.zlab{fill:var(--rlbl)}.zsub{fill:var(--rtx2)}.ztx{fill:var(--rtx)}
.zrule{stroke:var(--rline)}.ztx2{stroke:var(--rtx)}.ztrk{stroke:var(--ztrack)}.zring{stroke:var(--zring)}.zin{fill:var(--zin)}.ztick{stroke:var(--ztick)}
.zcard{fill:var(--zcardf);stroke:var(--zcards);stroke-width:3}.zneedle{fill:var(--rtx)}
#rSide{flex:0 0 172px}
#rSide .sb{min-height:40px;padding:0 10px}
#rSide .sb div{display:flex;align-items:baseline;gap:8px;white-space:nowrap}
#rSide .sb small{display:inline;margin:0;font-size:13px}

/* หน้าแดร็ก 5 รอบ */
.lap{position:absolute;inset:0;display:flex;gap:10px}
.lapSide{width:38%;display:flex;flex-direction:column;gap:10px;align-items:stretch;justify-content:center;text-align:center}
.lapSide .tabs{display:flex;gap:6px;justify-content:center}
.lapSide .tabb{flex:1;padding:0}
#lapStat{font-size:24px;color:var(--dim)}
#lapClock{font-size:96px;font-weight:800;color:var(--yel)}
.lapBtn{height:70px;border-radius:14px;border:1.5px solid #1d2f4d;background:#0a1220;color:#fff;font-size:26px;font-weight:700}
#lapGo{background:var(--blue);border-color:#6aa8ff}
#lapList{flex:1;display:flex;flex-direction:column;gap:8px;min-height:0}
.lapRow{flex:1;display:flex;align-items:center;gap:12px;padding:0 18px;border-radius:14px;background:var(--panel);border:2px solid var(--line)}
.lapRow.best{border-color:var(--green)}
.lapRow .n{flex:1;font-size:26px;font-weight:700}
.lapRow .n small{display:block;font-size:16px;font-weight:400;color:var(--dim)}
.lapRow .d{font-size:22px;color:var(--dim)}
.lapRow .t{font-size:48px;font-weight:800}
body.day #lapClock{color:#b36b00}
body.day .lapRow,body.day #lapClr{background:#fff;border-color:#a9bbd6;color:#16263f}
body.day .lapRow.best{border-color:#0d9a3c}
body.day .lapRow small,body.day .lapRow .d,body.day #lapStat{color:#4a5f80}
#rSide{gap:2px}
#rSide .sb{min-height:36px}
#rSide .mini{flex:0 0 auto}
#rSide .mini{display:flex;flex-direction:row;gap:4px}
#rSide .mini .btn{flex:1;min-width:0;padding-left:2px;padding-right:2px}

</style>
</head>
<body data-page="home">
<div id="stage"><div id="app">

  <!-- ===== แถบบน ===== -->
  <header id="top">
    <button id="btnBack" aria-label="กลับ"><span data-ic="back2"></span></button>
    <svg class="logo" viewBox="0 0 290 52" aria-label="NAT Racing">
      <defs><linearGradient id="lgR" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#ff3b4a"/><stop offset="1" stop-color="#d1001a"/></linearGradient></defs>
      <g transform="translate(205 0) skewX(-18)">
        <rect x="0" y="2" width="86" height="5.5" fill="#e10a1f"/><rect x="0" y="7.5" width="86" height="5.5" fill="#fff"/>
        <rect x="0" y="13" width="86" height="8" fill="#2236c8"/><rect x="0" y="21" width="86" height="5.5" fill="#fff"/><rect x="0" y="26.5" width="86" height="5.5" fill="#e10a1f"/>
      </g>
      <text x="4" y="42" font-family="Arial Black,Impact,system-ui,sans-serif" font-weight="900" font-style="italic" font-size="38" fill="#fff" stroke="#000" stroke-width="1" paint-order="stroke">NAT</text>
      <text x="78" y="44" font-family="Arial Black,Impact,system-ui,sans-serif" font-weight="900" font-style="italic" font-size="39" fill="url(#lgR)" stroke="#fff" stroke-width="1.2" paint-order="stroke">Racing</text>
      <path d="M78 49 Q150 40 240 46" stroke="#e10a1f" stroke-width="3" fill="none" stroke-linecap="round"/>
    </svg>
    <div class="ttl" id="ttl"></div>

    <div class="topR" id="topR-home">
      <i id="ecuDot"></i><span id="ecuTxt">ECU : --</span>
      <span class="sep"></span>
      <span class="kline"><span data-ic="car"></span>K-Line</span>
      <span class="ic-bt" id="icLink"><span class="ico" data-ic="wifi"></span></span>
      <span class="ic-gps" id="icGps"><span class="ico" data-ic="nav"></span></span>
      <span id="clock">--:--</span>
      <button class="gearBtn" data-go="settings" aria-label="ตั้งค่า"><span data-ic="gear"></span></button>
    </div>
    <div class="topR" id="topR-af"><div class="afhead">RPM <b class="y" id="afRpm">0</b> <span style="margin:0 10px">|</span> TPS <b class="g" id="afTps">0.0%</b></div></div>
    <div class="topR" id="topR-drive">
      <div class="recPill idle" id="recPill"><i></i><span>REC</span></div>
      <button class="stopBtn" id="recStop">หยุด</button>
    </div>
  </header>

  <main id="views">

    <!-- ===== HOME ===== -->
    <section class="view on" id="v-home"><div class="home">
      <div class="t-dial"><svg id="dialSvg" viewBox="0 0 400 300" preserveAspectRatio="xMidYMid meet"></svg>
        <div class="ctr"><div class="rpmv num" id="hRpm">0</div><div class="rpml">RPM</div><div class="wot" id="hWot"><span>WOT</span></div></div></div>
      <div class="tile t-gps"><div class="tl"><span data-ic="sat"></span>GPS Speed</div><div class="tv"><span class="num c-w" id="hSpd">--</span><small>km/h</small></div>
        <div class="tmax"><span class="ml">MAX</span><span class="num c-yel" id="hMax">--</span><small>km/h</small></div></div>
      <div class="tile t-af"><div class="tl c-w"><span data-ic="fuel" style="color:#ffd400"></span>AF</div><div class="tv"><span class="num c-green" id="hAf">--</span></div></div>
      <div class="tile t-tps"><div class="tl"><span data-ic="tps" style="color:#ffd400"></span>TPS</div><div class="tv"><span class="num c-yel" id="hTps">--</span><small style="color:#ffd400">%</small></div></div>
      <div class="tile t-map"><div class="tl"><span data-ic="map" style="color:#37b8ff"></span>MAP</div><div class="tv"><span class="num c-w" id="hMap">--</span><small>kPa</small></div></div>
      <div class="tile t-eot"><div class="tl"><span data-ic="therm" style="color:#ff2a3a"></span>EOT</div><div class="tv"><span class="num c-w" id="hEot">--</span><small>°C</small></div></div>
      <div class="tile t-heat" id="tHeat"><div class="tl"><span data-ic="therm" style="color:#ff2a3a"></span>ความร้อนเครื่อง</div><div class="tv"><span class="num c-w" id="hEct">--</span><small>°C</small></div></div>
      <div class="tile t-lt"><div class="tl"><span data-ic="pulse" style="color:#36f902"></span>LTFT</div><div class="tv"><span class="num c-green" id="hLt">--</span></div></div>
      <div class="tile t-st"><div class="tl"><span data-ic="pulse" style="color:#39cdfc"></span>STFT</div><div class="tv"><span class="num c-cyan" id="hSt">--</span></div></div>
      <div class="tile t-spk"><div class="tl"><span data-ic="plug" style="color:#ffd400"></span>องศาจุดระเบิด</div><div class="tv"><span class="num c-w" id="hSpk">--</span><small>°</small></div></div>
      <div class="tile t-inj"><div class="tl"><span data-ic="inj" style="color:#ffd400"></span>หัวฉีด INJ</div><div class="tv"><span class="num c-w" id="hInj">--</span><small>ms</small></div></div>
      <div class="tile t-mode" id="tMode"><div class="tl"><span data-ic="chip" style="color:#d608f7"></span>MODE</div><div class="tv"><span class="num c-purp" id="hMode" style="font-size:40px">--</span></div></div>
    </div></section>

    <!-- ===== R1, R2, R3 (A/F), R4 (DRAG) : ชื่อที่เห็น ; รหัสภายใน r1/r1p/r3/r4 ===== -->
    <section class="view" id="v-rpages"><div class="split">
      <div class="side" id="rSide">
        <button class="sb" data-r="r0"><div>R0<small>หน้าหลัก</small></div></button>
        <button class="sb on" data-r="r1"><div>R1<small>เกจกลม</small></div></button>
        <button class="sb" data-r="r1p"><div>R2<small>เกจรอบ+การ์ด</small></div></button>
        <button class="sb" data-r="r3"><div>R3<small>เกจ A/F</small></div></button>
        <button class="sb" data-r="r4"><div>R4<small>DRAG</small></div></button>
        <div class="sp"></div>
        <div class="mini"><button class="btn sm grn hide" id="rDg">ARM</button><button class="btn sm ghost" id="rGo">ดูบนเกจ</button></div>
      </div>
      <div class="main"><div class="rwrap">
        <svg class="rsvg" id="rSvg-r0" viewBox="0 0 320 240" preserveAspectRatio="xMidYMid meet"></svg>
        <svg class="rsvg on" id="rSvg-r1" viewBox="0 0 320 240" preserveAspectRatio="xMidYMid)NATHTML"
R"NATHTML( meet"></svg>
        <svg class="rsvg" id="rSvg-r1p" viewBox="0 0 320 240" preserveAspectRatio="xMidYMid meet"></svg>
        <svg class="rsvg" id="rSvg-r3" viewBox="0 0 288 216" preserveAspectRatio="xMidYMid meet"></svg>
        <svg class="rsvg" id="rSvg-r4" viewBox="0 0 320 240" preserveAspectRatio="xMidYMid meet"></svg>
      </div></div>
    </div></section>

    <!-- ===== AF MAP ===== -->
    <section class="view" id="v-afmap"><div class="split">
      <div class="side" id="afSide">
        <button class="sb on" data-af="table">AF Table</button>
        <button class="sb" data-af="tps">TPS Graph</button>
        <button class="sb" data-af="rpm">RPM Graph</button>
        <button class="sb" data-af="3d">3D Map</button>
        <div class="sp"></div>
        <div class="mini">
          <div class="chips" id="afKind"><button class="chip on" data-k="afr">AF</button><button class="chip" data-k="inj">INJ</button><button class="chip" data-k="igt">IGT</button></div>
          <button class="btn sm red" id="afRec"><span data-ic="rec"></span><span id="afRecT">REC</span></button>
          <button class="btn sm" id="afSave">บันทึกแมพ</button>
          <button class="btn sm ghost" id="afClr">ล้างแมพ</button>
        </div>
      </div>
      <div class="main">
        <div class="afwrap" id="afTable"></div>
        <div class="chartBox" id="afChartBox" style="display:none"><div class="pickrow" id="afPick"></div><canvas id="afCv"></canvas></div>
        <div class="afnote" id="afNote"></div>
      </div>
    </div></section>

    <!-- ===== DTC ===== -->
    <section class="view" id="v-dtc"><div class="split">
      <div class="side" id="dtcSide">
        <button class="sb on" data-dt="dtc">DTC</button>
        <button class="sb" data-dt="sens">Sensors</button>
        <button class="sb" data-dt="ft">Fuel Trim</button>
        <button class="sb" data-dt="o2">O2 Graph</button>
      </div>
      <div class="main" id="dtcPane">
        <div class="dtcmain" id="dtcTab-dtc">
          <div class="box">
            <div class="dtctop">
              <div class="dtcalert" id="dtcAlert"><span data-ic="warn"></span><span id="dtcAlertT">ยังไม่ได้อ่านรหัส</span></div>
              <div class="dtcbtns"><button class="btn sm ghost" id="dtcRead"><span data-ic="refresh"></span>อ่านรหัส</button><button class="btn" id="dtcClear"><span data-ic="trash"></span>ล้าง DTC</button></div>
            </div>
            <div class="dtclist" id="dtcList"></div>
          </div>
          <div class="box rt">
            <h4><span data-ic="check"></span>สถานะเซ็นเซอร์ (Realtime)</h4>
            <div class="rtgrid">
              <div class="rtcard">
                <div class="rtrow"><span>O2 Sensor</span><span><span class="num" id="rO2">--</span><small>V</small></span></div>
                <div class="rtrow"><span>ECT</span><span><span class="num" id="rEct">--</span><small>°C</small></span></div>
                <div class="rtrow"><span>IAT</span><span><span class="num" id="rIat">--</span><small>°C</small></span></div>
              </div>
              <div class="rtcard">
                <div class="rtrow"><span>MAP</span><span><span class="num" id="rMap">--</span><small>kPa</small></span></div>
                <div class="rtrow"><span>Battery</span><span><span class="num" id="rBat">--</span><small>V</small></span></div>
                <div class="rtrow"><span>Fuel Pump</span><span><span class="num" id="rPmp">--</span></span></div>
              </div>
            </div>
          </div>
        </div>
        <div class="dtcmain" id="dtcTab-sens" style="display:none"><div class="box" style="flex:1;overflow:auto" id="dtcSens"></div></div>
        <div class="dtcmain" id="dtcTab-ft" style="display:none"><div class="chartBox"><canvas id="ftCv"></canvas></div><div class="afnote"><span class="legend"><span><i style="background:#36f902"></i>LTFT</span><span><i style="background:#39cdfc"></i>STFT</span></span><span id="ftNow"></span></div></div>
        <div class="dtcmain" id="dtcTab-o2" style="display:none"><div class="chartBox"><canvas id="o2Cv"></canvas></div><div class="afnote"><span class="legend"><span><i style="background:#ffe500"></i>O2 (V)</span><span><i style="background:#39cdfc"></i>AF</span></span><span id="o2Now"></span></div></div>
      </div>
    </div></section>

    <!-- ===== SENSORS ===== -->
    <section class="view" id="v-sensors"><div class="sgrid" id="sGrid"></div></section>

    <!-- ===== GPS ===== -->
    <section class="view" id="v-gps"><div class="gpsv">
      <div class="gphd"><h2>GPS</h2><div class="gppill" id="gpPill"><i></i><span id="gpPillT">--</span></div></div>
      <div class="gpgrid">
        <div class="gcard gmain">
          <div class="gch"><h3>ความเร็ว (GPS)</h3><span class="gtag" id="gpTag">โมดูล GPS</span></div>
          <div class="gbig"><span class="num" id="gpSpd">--</span><small>km/h</small></div>
          <div class="gstats">
            <div class="gst"><div class="l">MAX</div><div class="v"><span class="num" id="gpMax">--</span><small>km/h</small></div></div>
            <div class="gst"><div class="l">เฉลี่ย</div><div class="v"><span class="num" id="gpAvg">--</span><small>km/h</small></div></div>
            <div class="gst"><div class="l">ระยะทริป</div><div class="v"><span class="num" id="gpDist">0.0</span><small>km</small></div></div>
            <div class="gst"><div class="l">เวลา</div><div class="v"><span class="num" id="gpTime">0:00</span><small>นาที</small></div></div>
          </div>
          <div class="gl">ความเร็วย้อนหลัง 60 วินาที</div>
          <svg class="ggraph" id="gpGraph" viewBox="0 0 520 150" preserveAspectRatio="none"></svg>
        </div>
        <div class="gcard gsat">
          <div class="gch"><h3>ดาวเทียม</h3></div>
          <div class="gsats" id="gpSats"></div>
          <div class="gchips"><span class="gchip" id="gcFound">พบโมดูล</span><span class="gchip" id="gcSearch">หาดาว</span><span class="gchip" id="gcLock">ล็อกแล้ว</span></div>
        </div>
        <div class="gcard gsrc">
          <div class="gch"><h3>แหล่งความเร็ว</h3></div>
          <div class="gseg" id="gpSrc"><button data-v="0">อัตโนมัติ</button><button data-v="1">ECU</button><button data-v="2">มือถือ</button><button data-v="3">โมดูล</button></div>
          <div class="gnote">อัตโนมัติ = โมดูล GPS &gt; มือถือ &gt; ECU</div>
          <button class="greset" id="gpReset">รีเซ็ต MAX / ระยะทริป</button>
        </div>
        <div class="gcard gmod">
          <div class="gch"><h3>โมดูล GPS ที่เกจ (NEO-6M)</h3></div>
          <div class="grow2"><span>สถานะ</span><b id="gmSt">--</b></div>
          <div class="grow2"><span>ความเร็วที่โมดูลอ่านได้</span><span class="gv"><span class="num" id="gmSpd">--</span><small>km/h</small></span></div>
          <div class="grow2"><span>อัตราอัปเดต</span><span class="gv"><span class="num" id="gmHz">--</span><small>Hz</small></span></div>
          <div class="grow2"><span>กำลังใช้งาน</span><span class="gbadge" id="gmUse">--</span></div>
        </div>
        <div class="gcard gph">
          <div class="gch"><h3>GPS มือถือ</h3></div>
          <div class="grow2"><span>สถานะ</span><b id="gpSt">--</b></div>
          <div class="grow2"><span>ความแม่นยำ</span><b class="w" id="gpAcc">--</b></div>
          <div class="grow2"><span>ความเร็วที่มือถืออ่านได้</span><span class="gv"><span class="num" id="gpPhSpd">--</span><small>km/h</small></span></div>
        </div>
      </div>
    </div></section>

    <!-- ===== แดร็ก 5 รอบ ===== -->
    <section class="view" id="v-lap"><div class="lap">
      <div class="lapSide">
        <div class="tabs" id="lapTabs"><button class="tabb" data-m="0">0-60</button><button class="tabb" data-m="1">0-100</button><button class="tabb" data-m="2">201 m</button><button class="tabb" data-m="3">402 m</button></div>
        <div id="lapStat"></div><div id="lapClock" class="num">0.00</div>
        <button class="lapBtn" id="lapGo" style="display:none">เริ่มชุดใหม่</butto)NATHTML"
R"NATHTML(n><button class="lapBtn" id="lapClr">ล้างผล</button>
      </div>
      <div id="lapList"></div>
    </div></section>

    <!-- ===== ไล่รถ ===== -->
    <section class="view" id="v-drive"><div class="drv">
      <div class="tabs" id="drvTabs"><button class="tabb on" data-dv="run">ไล่รถ</button><button class="tabb" data-dv="graph">กราฟ</button><button class="tabb" data-dv="sum">สรุปอาการ</button></div>
      <div class="drvbody on" id="dv-run">
        <div class="stats">
          <div class="stat"><span data-ic="flag" style="color:#ffd400"></span><div><div class="l">ความเร็วสูงสุด</div><div class="v num c-yel"><span id="dMaxSpd">--</span><small>km/h</small></div></div></div>
          <div class="stat"><span data-ic="dial" style="color:#ff9a1f"></span><div><div class="l">RPM สูงสุด</div><div class="v num c-yel"><span id="dMaxRpm">--</span><small>rpm</small></div></div></div>
          <div class="stat"><span data-ic="pulse" style="color:#39cdfc"></span><div><div class="l">AF เฉลี่ย</div><div class="v num c-cyan"><span id="dAvgAf">--</span></div></div></div>
          <div class="stat"><span data-ic="therm" style="color:#ff2a3a"></span><div><div class="l">อุณหภูมิสูงสุด</div><div class="v num c-red"><span id="dMaxT">--</span><small>°C</small></div></div></div>
        </div>
        <div class="chartBox"><canvas id="drvCv"></canvas></div>
      </div>
      <div class="drvbody" id="dv-graph">
        <div class="chartBox"><div class="tgl" id="gTgl"></div><canvas id="drvCv2"></canvas></div>
      </div>
      <div class="drvbody" id="dv-sum"><div class="sumwrap" id="sumWrap"></div></div>
    </div></section>

    <!-- ===== ตั้งค่า ===== -->
    <section class="view" id="v-settings">
      <div class="slist" id="setList">
        <button class="srowbtn" id="dayRow"><span class="ic" style="color:#ffb300"><span data-ic="sun"></span></span><span class="t">โหมดกลางวัน<small>พื้นสว่าง อ่านง่ายกลางแดด — แอปและหน้าจอเกจเปลี่ยนพร้อมกัน</small></span><span class="sw" id="daySw"></span></button>
        <button class="srowbtn" data-set="ui"><span class="ic"><span data-ic="gear"></span></span><span class="t">ตั้งค่าการแสดงผล (UI)</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="theme"><span class="ic" style="color:#ff9a00"><span data-ic="sliders"></span></span><span class="t">สีหน้าจอเกจ (ธีม / กำหนดสีเอง)</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="rot"><span class="ic" style="color:#37dbff;font-size:40px">⟳</span><span class="t">กลับหัวหน้าจอเกจ 180°</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="log"><span class="ic"><span data-ic="sliders"></span></span><span class="t">ตั้งค่าการเก็บข้อมูล / Log</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="veh"><span class="ic"><span data-ic="car"></span></span><span class="t">เลือกโมเดลรถ / โปรโตคอล</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="conn"><span class="ic" style="color:#1e8bff"><span data-ic="wifi"></span></span><span class="t">การเชื่อมต่อ ECU / เกจ (Wi-Fi)</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="alert"><span class="ic" style="color:#1e90ff"><span data-ic="bell"></span></span><span class="t">แจ้งเตือน (เตือนความร้อน/น้ำมันหนา)</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="wifi"><span class="ic" style="color:#2cf53a"><span data-ic="wifi"></span></span><span class="t">เปลี่ยนชื่อ / รหัส Wi-Fi ของเกจ</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="logo"><span class="ic" style="color:#18e0ff"><span data-ic="image"></span></span><span class="t">เปลี่ยนโลโก้หน้าบูตของเกจ</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="sdfiles"><span class="ic" style="color:#18e0ff"><span data-ic="image"></span></span><span class="t">ไฟล์ในการ์ด SD (เพิ่ม/เลือกไฟล์แฟลช)</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" id="goTuner"><span class="ic" style="color:#a3ff12"><span data-ic="sliders"></span></span><span class="t">จูนแมพ ECU (Tuner)</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="flash"><span class="ic" style="color:#ff5b6b"><span data-ic="warn"></span></span><span class="t">แฟลช ECU ผ่าน Wi-Fi</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="about"><span class="ic" style="color:#1e90ff"><span data-ic="info"></span></span><span class="t">เกี่ยวกับแอป</span><span class="ch" data-ic="chev"></span></button>
      </div>
      <div class="opts" id="setOpts" style="display:none"></div>
      <div class="opts" id="thPane" style="display:none"></div>
      <div class="opts" id="wlPane" style="display:none">
        <div class="fpsub" id="wlTop">กำลังเชื่อมต่อเกจ…</div>
        <div class="fpcard">
          <h3>ตั้งชื่อและรหัสผ่านใหม่</h3>
          <div class="wlf"><label for="wlSsid">ชื่อ Wi-Fi ใหม่ (สูงสุด 32 ไบต์ · ไทยตัวละ 3 ไบต์)</label><input type="text" id="wlSsid" maxlength="32" autocomplete="off" autocapitalize="off" spellcheck="false"></div>
          <div class="wlf"><label for="wlPass">รหัสผ่าน Wi-Fi ใหม่ (8–63 ตัว อังกฤษ/ตัวเลข/สัญลักษณ์)</label><input type="password" id="wlPass" maxlength="63" autocomplete="new-password" autocapitalize="off" spellcheck="false"></div>
          <div class="wlf"><label for="wlPass2">พิมพ์รหัสผ่านใหม่อีกครั้ง</label><input type="password" id="wlPass2" maxlength="63" autocomplete="new-password" autocapitalize="off" spellcheck="false"></div>
          <div class="wlf"><label for="wlOld">รหัสผ่านปัจจุบันของเกจ</label><input type="password" id="wlOld" maxlength="63" autocomplete="off" autocapitalize="off" spellcheck="false"></div>
          <div class="lgopt"><span>แสดงรหัสผ่าน</span><div class="sw" id="wlShow"></div></div>
          <div class="fpmsg" id="wlMsg">เมื่อกด "บันทึก" เกจจะรีสตาร์ท Wi-Fi และมือถือจะหลุด ให้ไปต่อ Wi-Fi ชื่อใหม่ในตั้งค่าของมือถือ แล้วเปิดแอปอีกครั้ง</div>
          <div class="fpbtns"><button class="btn grn" id="wlSave" disabled>บันทึกและรีสตาร์ท Wi-Fi</button></div>
          <div class="fpbtns"><button class="btn red" id="wlReset" disabled>กลับเป็นชื่อ/รหัสเดิมจากโรงงาน</button></div>
        </div>
      </div>
      <div class="opts" id="lgPane" style="display:none">
        <div class="fpsub" id="lgTop">กำลังเชื่อมต่อเกจ…</div>
        <div class="fpcard">
          <h3>โลโก้ที่เกจใช้อยู่</h3>
          <canvas id="lgCur" class="lgcv hide"></canvas>
          <div class="fpsub" id="lgCurTxt"></div>
          <div class="fpbtns"><button class="btn ghost" id="lgShow" disabled>ดูบนจอเกจ</button><button class="btn red" id="lgReset" disabled>กลับเป็นโลโก้เดิม</button></div>
        </div>
        <div class="fpcard">
          <h3>เลือกรูปใหม่</h3>
          <label class="fpfile" for="lgFile" id="lgLbl">แตะเพื่อเลือกรูปจากมือถือ</label>
          <input type="file" id="lgFile" class="hide" accept="image/*">
          <canvas id="lgPrev" class="lgcv hide"></canvas>
          <div class="lgopt"><span>การจัดวางรูป</span><div class="seg" id="lgFit"><button data-v="cover" class="on">เต็มจอ (ครอป)</button><button data-v="contain">เห็นครบ (ขอบดำ)</button><button data-v="stretch">ยืดเต็ม</button></div></div>
          <div class="lgopt"><span>ลดเม็ดสี (Dither) ให้ภาพไล่สีเนียน</span><div class="sw on" id="lgDith"></div></div>
          <div class="fpbar hide" id="lgBar"><i id="lgFill"></i></div>
          <div class="fpsub" id="lgMsg">รูปจะถูกย่อเป็นขนาดจอเกจ (320×240) ในมือถือก่อนส่ง ใช้เวลาไม่กี่วินาที</div>
          <div class="fpbtns"><button class="btn grn" id="lgSend" disabled>อัปโหลดไปเกจ</button></div>
        </div>
      </div>
      <div class="opts" id="sdPane" style="display)NATHTML"
R"NATHTML(:none">
        <div class="fpsub" id="sdTop">เก็บไฟล์ .bin ลงการ์ด SD ของเกจ แล้วเลือกไฟล์จากหน้าจอเกจหรือจากที่นี่</div>
        <div class="fpcard" id="sdCard">
          <div class="fptop"><h3 style="margin:0">ไฟล์ในการ์ด SD</h3><span class="fpchip" id="sdChip">--</span></div>
          <div class="fpbar"><i id="sdFill"></i></div>
          <div class="fpsub" id="sdInfo">กำลังอ่านการ์ด…</div>
          <label class="fpfile" for="sdFileIn" id="sdLbl">แตะเพื่อเลือกไฟล์ .bin เก็บลงการ์ด SD (เลือกได้หลายไฟล์)</label>
          <input type="file" id="sdFileIn" class="hide" multiple accept=".bin,.BIN,application/octet-stream">
          <input type="file" id="sdDirIn" class="hide" webkitdirectory multiple>
          <div class="fpbtns"><button class="btn ghost" id="sdNewDir">📁 สร้างโฟลเดอร์</button><button class="btn ghost" id="sdDirBtn">เพิ่มทั้งโฟลเดอร์</button></div>
          <div class="fpbar hide" id="sdUpBar"><i id="sdUpFill"></i></div>
          <div class="fpsub" id="sdMsg"></div>
          <div id="sdList"></div>
          <div class="fpbtns"><button class="btn ghost" id="sdRefresh">รีเฟรชรายการ</button></div>
          <div class="fpsub">เลือกไฟล์ → "เลือกแฟลช" จะคัดลอกเข้าเกจ แล้วไปที่ ตั้งค่า → "แฟลช ECU ผ่าน Wi-Fi" ขั้นตอน "2 · เริ่มแฟลช" (หรือเลือกจากจอเกจ: ระบบ → SD FLASH) · ระหว่างเข้าถึงการ์ด ทัชบนเกจหยุดตอบชั่วครู่</div>
        </div>
      </div>
      <div class="opts" id="fpPane" style="display:none">
        <div class="fpsub" id="fpTop">กำลังเชื่อมต่อเกจ…</div>
        <div class="fpcard" id="fpUp">
          <h3>1 · ไฟล์ (.bin) — อัปโหลดตรงเข้าเกจ (ไม่ผ่านการ์ด SD)</h3>
          <label class="fpfile" for="fpFileIn" id="fpLbl">แตะเพื่อเลือกไฟล์ .bin จากมือถือ</label>
          <input type="file" id="fpFileIn" class="hide" accept=".bin,.BIN,.rom,.hex,application/octet-stream">
          <div class="fpbar hide" id="fpUpBar"><i id="fpUpFill"></i></div>
          <div class="fpsub" id="fpUpMsg"></div>
          <div class="fpsub" id="fpFile">ยังไม่มีไฟล์ในเกจ</div>
          <div class="fpbtns"><button class="btn ghost" id="fpClear" disabled>ล้างไฟล์ในเกจ</button></div>
        </div>
        <div class="fpcard" id="fpGoCard">
          <h3>2 · เริ่มแฟลช</h3>
          <div class="fpwarn">⚠ แฟลชผิดไฟล์/ไฟตกระหว่างเขียน อาจทำให้กล่องใช้ไม่ได้ ใช้กับกล่องรุ่นเดียวกับที่โปรแกรมแฟลชเดิมใช้</div>
          <div class="fpbtns"><button class="btn ghost" id="fpArm" disabled>เตรียม ECU ล่วงหน้า (เร็วขึ้น ~11 วิ)</button></div>
          <div class="fpmsg" id="fpArmMsg" style="display:none"></div>
          <div class="fpbtns"><button class="btn ghost" id="fpDry" disabled>ซ้อม (ไม่ส่งเข้า ECU)</button><button class="btn red" id="fpGo" disabled>เริ่มแฟลชจริง</button></div>
          <div class="fpmsg err hide" id="fpErr"></div>
        </div>
        <div class="fpcard">
          <div class="fptop"><h3 style="margin:0">สถานะ</h3><span class="fpchip" id="fpPhase">IDLE</span></div>
          <div class="fppct"><span id="fpPct">0</span><small>%</small></div>
          <div class="fpbar"><i id="fpFill"></i></div>
          <div class="fprow"><span>บล็อก</span><b id="fpBlk">--</b></div>
          <div class="fprow"><span>ที่อยู่ที่กำลังเขียน</span><b id="fpAddr">--</b></div>
          <div class="fprow"><span>เวลา / เหลือ</span><b id="fpTime">--</b></div>
          <div class="fprow"><span>ส่งซ้ำ</span><b id="fpRetry">0</b></div>
          <div class="fprow"><span>สถานะ ECU</span><b id="fpSt">--</b></div>
          <div class="fpmsg" id="fpMsg">พร้อม</div>
          <div class="fpbtns"><button class="btn ghost hide" id="fpAbort">ยกเลิก (ก่อนลบเท่านั้น)</button><button class="btn grn hide" id="fpAck">ปิดผลลัพธ์</button></div>
          <div class="fplog" id="fpLog"></div>
        </div>
      </div>
    </section>

  </main>

  <!-- ===== แถบเมนูล่าง ===== -->
  <nav id="nav">
    <button class="nb on" data-go="home"><span data-ic="home"></span>Home</button>
    <button class="nb" data-go="rpages"><span data-ic="dial"></span>เกจ R</button>
    <button class="nb" data-go="lap"><span data-ic="flag"></span>แดร็ก</button>
    <button class="nb" data-go="afmap"><span data-ic="bars"></span>AF Map</button>
    <button class="nb" data-go="dtc"><span data-ic="warn"></span>DTC<span class="badge" id="dtcBadge">0</span></button>
    <button class="nb" data-go="sensors"><span data-ic="pulse"></span>Sensors</button>
    <button class="nb" data-go="gps"><span data-ic="pin"></span>GPS<span class="newb" id="gpsNew">ใหม่</span></button>
    <button class="nb" data-go="drive"><span data-ic="car"></span>ไล่รถ</button>
    <button class="nb" data-go="settings"><span data-ic="gear"></span>ตั้งค่า</button>
  </nav>

  <div id="alertbar"></div>
  <div id="banner"><span id="banMsg"></span><button id="banBtn">ลองใหม่</button></div>
  <div id="toast"></div>
  <div id="modal"><div class="box"><div class="msg" id="mdMsg"></div><div class="btns"><button class="btn ghost" id="mdNo">ยกเลิก</button><button class="btn red" id="mdYes">ยืนยัน</button></div></div></div>
</div></div>
<script>
/* ระบบสองภาษา EN / TH ของแอป (ไฟล์นี้ต้องโหลดก่อนไฟล์อื่น)
   - T("ข้อความไทย")  : โหมด EN คืนคำอังกฤษ , โหมด TH คืนข้อความเดิม
   - FW("ENGLISH")    : แปลข้อความภาษาอังกฤษที่เฟิร์มแวร์ส่งมา (สถานะแฟลช/รหัสเสีย/ข้อผิดพลาด) เป็นไทยเมื่ออยู่โหมด TH
   - ภาษาเก็บใน localStorage "nat.lang" ; เปลี่ยนภาษาแล้วเกจเปลี่ยนตาม (P lang) และถ้าเปลี่ยนที่เกจ แอปก็เปลี่ยนตาม */
const LANG = (() => { try { const v = localStorage.getItem("nat.lang"); if (v === "en" || v === "th") return v; } catch (e) {} return "th"; })();
const I18N_EN = {"พร้อม · ทับรอบเก่าสุด":"Ready · replaces oldest","พร้อม · รอบที่ ":"Ready · run ","บันทึกแล้ว ":"Saved ","สายพาน":"Belt","จูนแมพ ECU (Tuner)":"ECU Map Tuner","ชื่อใหม่ (ภาษาไทย/อังกฤษได้ ไม่เกิน 55 ตัวอักษร)":"New name (Thai or English, up to 55 characters)","ไฟล์ในการ์ด SD (เพิ่ม/เลือกไฟล์แฟลช)":"Files on SD card (add / pick flash file)","ไฟล์ในการ์ด SD":"Files on SD card","เก็บไฟล์ .bin ลงการ์ด SD ของเกจ แล้วเลือกไฟล์จากหน้าจอเกจหรือจากที่นี่":"Store .bin files on the gauge SD card, then pick a file from the gauge screen or from here","ภาษา / Language":"Language","เปลี่ยนทั้งแอปและหน้าจอเกจพร้อมกัน":"Changes the app and the gauge screen together","  /  เหลือ ~":"  /  left ~"," (เลือก \"คงการเชื่อมต่อไว้\") จากนั้นเปิดแอปอีกครั้ง":" (choose \"Stay connected\") then open the app again"," rpm (ตั้งเตือนไว้ที่ ":" rpm (alert set at "," rpm • AF เฉลี่ย ":" rpm • avg AF "," | ช่องว่าง (–) = ยังไม่มีข้อมูล":" | blank (–) = no data yet"," | ตัวอย่าง ":" | samples "," · แบต ":" · batt "," ก่อน":" first"," ดาว":" sats"," ตัวอย่าง":" samples"," นาที<small>เร็วสุด ":" min<small>top speed "," ปกติ":" normal"," รายการ":" items"," วิ) — กด \"เริ่มแฟลชจริง\" ได้เลย ; ข้อมูลสดบนเกจหยุดชั่วคราว":" s) — you can press \"Start real flash\"; live data on the gauge pauses for now"," แล้ว":" "," แล้ว (ถ้ามีถามว่า 'ไม่มีอินเทอร์เน็ต' ให้เลือกคงการเชื่อมต่อไว้)":" (if asked 'No internet', choose to stay connected)"," ไบต์":" bytes"," ไบต์)":" bytes)"," — ดูที่หน้า DTC":" — see the DTC page","\" ด้วยรหัสผ่านใหม่":"\" with the new password","\" และตั้งรหัสผ่านใหม่? มือถือจะหลุดจากเกจทันที ต้องต่อชื่อใหม่เอง":"\" and set a new password? The phone will drop off the gauge immediately; you must join the new name yourself","\">ดั้งเดิม</button>":"\">Default</button>","\">ดู</button><button class=\"btn sm ghost\" data-scsv=\"":"\">View</button><button class=\"btn sm ghost\" data-scsv=\"","\">ลบ</button></div>":"\">Delete</button></div>","% ของเวลา":"% of time",")  — แตะเพื่อเลือกใหม่":")  — tap to choose again","1 · ไฟล์ (.bin)":"1 · File (.bin)","2 · เริ่มแฟลช":"2 · Start flash","5 นาที":"5 min","</svg><div style=\"font-size:24px;font-weight:700\">NAT Smart Gauge</div><div class=\"note\">เวอร์ชันแอป 2.0.0 — เกจส่งเฉพาะค่า หน้าจอวาดบนมือถือ</div></div>":"</svg><div style=\"font-size:24px;font-weight:700\">NAT Smart Gauge</div><div class=\"note\">App version 2.0.0 — the gauge sends values only; the screen)NATHTML"
R"NATHTML( is drawn on the phone</div></div>","<button class=\"btn ghost sm thBack\" data-thback=\"1\">‹ กลับรายการกลุ่ม</button><div class=\"opt\"><div class=\"t\">":"<button class=\"btn ghost sm thBack\" data-thback=\"1\">‹ Back to group list</button><div class=\"opt\"><div class=\"t\">","<button data-thall=\"0:0\">ดั้งเดิม</button>":"<button data-thall=\"0:0\">Default</button>","<div class=\"box sinfo\"><div class=\"kv\"><span>รหัส ECU</span><b id=\"siId\">--</b></div><div class=\"kv\"><span>จำนวนแฟลช ECU</span><b id=\"siFl\">--</b></div><div class=\"kv\"><span>อัตราอ่าน ECU</span><b id=\"siRt\">--</b></div><div class=\"kv\"><span>ข้อผิดพลาดการอ่าน</span><b id=\"siEr\">--</b></div></div>":"<div class=\"box sinfo\"><div class=\"kv\"><span>ECU ID</span><b id=\"siId\">--</b></div><div class=\"kv\"><span>ECU flash count</span><b id=\"siFl\">--</b></div><div class=\"kv\"><span>ECU read rate</span><b id=\"siRt\">--</b></div><div class=\"kv\"><span>Read errors</span><b id=\"siEr\">--</b></div></div>","<div class=\"note\" style=\"padding-top:10px\">ประวัติรหัสที่เคยเกิด: ":"<div class=\"note\" style=\"padding-top:10px\">Past code history: ","<div class=\"note\">กลุ่มนี้ใช้ภาพพื้นหลังสำเร็จรูป สีพื้นหลังและกรอบที่อยู่ในภาพจะไม่เปลี่ยน (เปลี่ยนเฉพาะตัวเลข ข้อความ และแถบที่เกจวาดทับ)</div>":"<div class=\"note\">This group uses a ready-made background image; the background and frame colors inside the image will not change (only the numbers, text and bars the gauge draws on top)</div>","<div class=\"note\">ค่า MAP / IAT / ความเร็วจาก ECU แสดงเมื่อเกจส่งมา; ความเร็วบนแอปใช้ GPS มือถือ</div>":"<div class=\"note\">MAP / IAT / speed from the ECU are shown when the gauge sends them; speed in the app uses the phone GPS</div>","<div class=\"note\">ยังไม่มีข้อมูล — กด REC ที่แท็บ \"ไล่รถ\"</div>":"<div class=\"note\">No data yet — press REC in the \"Run log\" tab</div>","<div class=\"opt\"><div class=\"t\">กำหนดสีเอง":"<div class=\"opt\"><div class=\"t\">Custom colors","<div class=\"opt\"><div class=\"t\">หรือตั้งแยกตามกลุ่มหน้า<small>แตะกลุ่มเพื่อเลือกธีม / กำหนดสีเอง</small></div></div>":"<div class=\"opt\"><div class=\"t\">Or set per page group<small>Tap a group to choose a theme / custom colors</small></div></div>","<div class=\"opt\"><div class=\"t\">ใช้ธีมเดียวกันทุกกลุ่ม<small>แตะแล้วทุกหน้าเปลี่ยนพร้อมกัน</small></div></div><div class=\"thChips\">":"<div class=\"opt\"><div class=\"t\">Use one theme for all groups<small>Tap to change every page at once</small></div></div><div class=\"thChips\">","<div class=\"sessions\"><h5>การไล่รถที่บันทึกไว้":"<div class=\"sessions\"><h5>Saved runs","<div class=\"thBtns\"><button class=\"btn sm\" data-thpeek=\"1\">ดูบนเกจ</button><button class=\"btn sm ghost\" data-thmsg=\"1\">บันทึกแล้วอัตโนมัติ</button></div>":"<div class=\"thBtns\"><button class=\"btn sm\" data-thpeek=\"1\">Show on gauge</button><button class=\"btn sm ghost\" data-thmsg=\"1\">Saved automatically</button></div>","<small>ตอนนี้ใช้ค่ากำหนดเอง</small>":"<small>Currently using custom colors</small>","<small>รหัส Honda ":"<small>Honda code ","<small>แตะช่องสีเพื่อแก้ (เริ่มจากธีมที่เลือกอยู่)</small>":"<small>Tap a color box to edit (starts from the selected theme)</small>","<text id=\"r4Lb\" x=\"12\" y=\"146\" class=\"rt rLbl\" font-size=\"12\">ระยะ</text><text id=\"r4Dist\" x=\"138\" y=\"151\" class=\"rt rTx\" text-anchor=\"end\" font-size=\"17\">0</text><text id=\"r4Un\" x=\"142\" y=\"146\" class=\"rt rTx2\" font-size=\"12\">m</text>":"<text id=\"r4Lb\" x=\"12\" y=\"146\" class=\"rt rLbl\" font-size=\"12\">Dist</text><text id=\"r4Dist\" x=\"138\" y=\"151\" class=\"rt rTx\" text-anchor=\"end\" font-size=\"17\">0</text><text id=\"r4Un\" x=\"142\" y=\"146\" class=\"rt rTx2\" font-size=\"12\">m</text>","<text x=\"144\" y=\"166\" class=\"rt rTx2\" text-anchor=\"middle\" font-size=\"12.5\">อัตราส่วน A/F</text>":"<text x=\"144\" y=\"166\" class=\"rt rTx2\" text-anchor=\"middle\" font-size=\"12.5\">A/F ratio</text>","AF (อัตราส่วนผสม)":"AF (air-fuel ratio)","AF บางกว่า":"AF leaner","AF หนากว่า":"AF richer","AF เฉลี่ย":"Average AF","AF แกว่งเพียง ±":"AF swings only ±","DTC และสถานะเซ็นเซอร์":"DTC and sensor status","Duty หัวฉีด":"Injector duty","ECU ต้องชดเชยมาก แปลว่าการจ่ายน้ำมัน/อากาศผิดจากแมพ — ตรวจรั่วอากาศ หัวฉีดตัน ปั๊มอ่อน หรือรีเซ็ตค่าเรียนรู้":"The ECU has to compensate a lot, meaning fuel/air delivery differs from the map — check for air leaks, clogged injectors, a weak pump, or reset the learned values","ECU พร้อมแล้ว (เตรียมไว้ ":"ECU ready (armed ","ECU ยังไม่ล็อกโหมด — ควรล็อกโหมดด่วนก่อนไล่รถเพื่อให้ผลแม่นยำ":"The ECU mode is not locked — lock quick mode before a run for accurate results","ECU ออนไลน์":"ECU online","ECU ไม่ได้ต่อ":"ECU not connected","GPS มือถือ":"Phone GPS","GPS มือถือใช้งานได้":"Phone GPS available","LTFT ค่อนข้างสูง ±":"LTFT fairly high ±","RPM สูงสุด":"Max RPM","RPM ใหญ่":"Big RPM","STFT แกว่งมาก (σ ":"STFT swinging a lot (σ ","Sensors และข้อมูลเครื่อง":"Sensors and engine data","TPS (องศา ECU 0-72.5)":"TPS (ECU angle 0-72.5)","Wi-Fi ปัจจุบันของเกจ: ":"Current gauge Wi-Fi: ","Wi-Fi เกจ":"Gauge Wi-Fi","°C (เกินที่ตั้งเตือน ":"°C (above the alert at ","°C ปกติ":"°C normal","°C ใกล้ค่าเตือน":"°C near alert","กรอบ / สีเน้น":"Border / accent","กราฟ":"Graph","กลับ":"Back","กลับเป็นค่าเดิม":"Restore previous","กลับเป็นชื่อ/รหัสเดิมจากโรงงาน":"Restore factory name/password","กลับเป็นโลโก้เดิม":"Restore original logo","กลับเป็นโลโก้เดิมแล้ว":"Original logo restored","กลับไปใช้ค่าทัชหน้าจอเกจจากโรงงาน? (ลบค่าที่ปรับ 5 จุดไว้)":"Restore the factory gauge touch calibration? (deletes the 5-point calibration)","กลับไปใช้ชื่อและรหัสผ่าน Wi-Fi เดิมจากโรงงาน (ค่าใน config.h ของเฟิร์มแวร์)? มือถือจะหลุดจากเกจ":"Restore the factory Wi-Fi name and password (values in the firmware's config.h)? The phone will drop off the gauge","การจัดวางรูป":"Image layout","การเชื่อมต่อ ECU / เกจ (Wi-Fi)":"ECU / gauge connection (Wi-Fi)","การเชื่อมต่อขาดระหว่างอัปโหลด":"Connection lost during upload","การไล่รถที่เก็บในแอป":"Runs stored in the app","การ์ด / แถบ":"Cards / bars","กำลังดี":"Good","กำลังประมวลผลรูป…":"Processing image…","กำลังรีเซ็ต ECU…":"Resetting ECU…","กำลังลบรหัส…":"Clearing codes…","กำลังวิ่ง":"Running","กำลังส่งไปเกจ…":"Sending to gauge…","กำลังหาดาว…":"Searching for satellites…","กำลังหาดาว… ":"Searching for satellites… ","กำลังอัปโหลด…":"Uploading…","กำลังอ่านค่าธีมจากเกจ…":"Reading theme from gauge…","กำลังอ่านรหัส…":"Reading codes…","กำลังเชื่อมต่อ":"Connecting","กำลังเชื่อมต่อเกจ…":"Connecting to gauge…","กำลังเชื่อมต่อเกจ… ต่อ Wi-Fi ชื่อ ":"Connecting to gauge… join Wi-Fi named ","กำลังเชื่อมต่อใหม่…":"Reconnecting…","กำลังเตรียม ECU…":"Preparing ECU…","กำลังใช้งาน":"In use","กำหนดเอง":"Custom","กุญแจ ON เครื่องดับ แบตเตอรี่เต็ม (ต่อชาร์จถ้าได้)":"Key ON, engine off, battery fully charged (connect a charger if possible)","กุญแจ ON เครื่องดับ แบตเตอรี่เต็ม (ต่อที่ชาร์จถ้าได้)":"Key ON, engine off, battery fully charged (connect a charger if possible)","ขอยกเลิก":"Cancel requested","ขาวคาร์บอน":"Carbon white","ข้อผิดพลาดการอ่าน":"Read errors","ข้อมูล":"Data","ข้อมูลยังน้อย":"Not enough data","ข้อมูลรวม":"Overview","ครั้งต่อวินาที":"times per second","ควรระวังการเร่งหนักต่อเนื่อง":"Be careful with sustained hard acceleration","ความร้อนเครื่อง":"Engine heat","ความสว่างหน้าจอเกจ":"Gauge screen brightness","ความเร็ว":"Speed","ความเร็ว (GPS)":"Speed (GPS)","ความเร็วที่มือถืออ่านได้":"Speed read by the phone","ความเร็วที่โมดูลอ่านได้":"Speed read by the module","ความเร็วยักษ์":"Giant speed","ความเร็วย้อนหลัง 60 วินาที":"Speed, last 60 seconds","ความเร็วสูงสุด":"Top speed","ความแม่นยำ":"Accuracy","คัดลอก CSV ไว้ในคลิปบอร์ดแล้ว":"CSV copied to clipboard","ค่า":"Value","ค่าชดเชย (LTFT) ปกติ":"Fuel trim (LTFT) normal","ค่าชดเชยระยะยาว (LTFT) สูง: เฉลี่ย ±":"Long-term fuel trim (LTFT) high: average ±","ค่าชดเชยระยะสั้นแกว่ง อาจเป็นเซ็นเซอร์ O2 เริ่มเสื่อม/โหมดเด้ง (ยังไม่ล็อกโหมด)":"Short-term trim swinging; the O2 sensor may be aging / bounce mode (mode not lock)NATHTML"
R"NATHTML(ed)","ค่า MAX":"Peak values","ค่าสูง":"High value","ค่าหัวฉีด":"Injector values","ค่าเริ่มต้น 192.168.4.1 — Wi-Fi: ":"Default 192.168.4.1 — Wi-Fi: ","ค้างหน้าจอแอปไว้":"Keep app screen on","จบรอบ · แตะ = รอบใหม่":"Finished · tap = new run","จะไม่ปิดกุญแจ ไม่ถอดสาย ไม่ปิด Wi-Fi จนกว่าจะขึ้น DONE":"Will not turn the key off, unplug, or turn Wi-Fi off until DONE appears","จำนวนช่องที่มีข้อมูล ":"Cells with data ","จำนวนมือถือที่ต่อเกจ: ":"Phones connected to the gauge: ","จำนวนแฟลช ECU":"ECU flash count","จุดระเบิด":"Ignition","จุดระเบิด (° ก่อน TDC)":"Ignition (° BTDC)","ชื่อ \"":"Name \"","ชื่อ Wi-Fi ใหม่ (สูงสุด 32 ไบต์ · ไทยตัวละ 3 ไบต์)":"New Wi-Fi name (max 32 bytes · each Thai letter is 3 bytes)","ชื่อ Wi-Fi ไม่ถูกต้อง (ต้องยาว 1–32 ไบต์)":"Invalid Wi-Fi name (must be 1–32 bytes)","ชื่อและรหัสผ่านเดิมจากโรงงาน (ตาม config.h)":"Factory default name and password (per config.h)","ช่วงคันเร่ง ≥70% ผสมบางกว่าเป้าหมาย 12.2–13.2 เสี่ยงร้อน/น็อค/กำลังตก ควรเติมน้ำมันที่ช่วงรอบนี้ หรือตรวจรั่วอากาศ/หัวฉีด/ปั๊ม":"Throttle ≥70%: mixture leaner than the 12.2–13.2 target — risk of overheating/knock/power loss. Add fuel in this RPM range, or check air leaks/injectors/pump","ช่วงคันเร่งน้อยหนากว่าปกติ อาจเปลืองน้ำมัน":"Light throttle richer than normal; may waste fuel","ช่วงเดินทาง: AF ":"Cruise: AF ","ช่วงเดินทาง: บางเกิน (AF ":"Cruise: too lean (AF ","ช่วงเดินทาง: หนา (AF ":"Cruise: rich (AF ","ช่องที่มีข้อมูล ":"Cells with data ","ซ้อม (ไม่ส่งเข้า ECU)":"Dry run (nothing sent to ECU)","ดั้งเดิม":"Default","ดาวน์โหลด ":"Download ","ดาวเทียม":"Satellites","ดูบนจอเกจ":"Show on gauge screen","ดูบนเกจ":"Show on gauge","ตอนคันเร่ง ≥60% ในแอป":"At throttle ≥60% in the app","ตอนนี้ใช้รูปที่คุณอัปโหลด":"Currently using the image you uploaded","ตอนนี้ใช้โลโก้เดิมของเฟิร์มแวร์":"Currently using the firmware's original logo","ตัวหนังสือรอง":"Secondary text","ตัวหนังสือหลัก":"Primary text","ตัวอย่างด้านบนคือภาพที่จะแสดงบนจอเกจ กด \"อัปโหลดไปเกจ\" เพื่อบันทึก":"The preview above is what will show on the gauge screen. Press \"Upload to gauge\" to save.","ตัวอย่างแมพที่เกจ":"Map preview on gauge","ตั้งค่า":"Settings","ตั้งค่าการเก็บข้อมูล / Log":"Logging / data collection settings","ตั้งค่าการแสดงผล (UI)":"Display settings (UI)","ตั้งค่าต่างๆ":"Miscellaneous settings","ตั้งชื่อและรหัสผ่านใหม่":"Set new name and password","ตารางเก็บค่า AF รายละเอียด":"Detailed AF value table","ติดเกียร์":"In gear","ต่อ ECU ใหม่":"Reconnect ECU","ต่อ TX ของโมดูลเข้า IO35 ของเกจ":"Connect the module's TX to the gauge's IO35","ต่อ Wi-Fi ":"Join Wi-Fi ","ต่ำกว่าค่าเตือน ":"Below alert ","ต้องมีข้อมูลอย่างน้อยประมาณ 10 วินาทีขึ้นไป — กด REC ที่แท็บ \"ไล่รถ\" แล้วขับหรือเร่งเครื่องตามปกติ จากนั้นกด หยุด":"Needs at least about 10 seconds of data — press REC in the \"Run log\" tab, then drive or rev normally, then press Stop","ต้องอัปเดตเฟิร์มแวร์เกจ":"Gauge firmware needs updating","ทดสอบ":"Test","ทดสอบการแจ้งเตือน":"Test alerts","ทำงาน":"Active","ที่อยู่ที่กำลังเขียน":"Address being written","ที่อยู่เกจ (IP)":"Gauge address (IP)","ท้ายระยะ":"End of run","นาที":"min","น้ำมัน / ไอเสีย":"Fuel / exhaust","น้ำมันหนา AF ":"Rich AF ","น้ำมันหนาเกินไป เปลืองและอาจทำให้รอบแรงไม่ไป/หัวเทียนดำ ลองลดน้ำมันช่วงนี้":"Too rich: wastes fuel and may cause weak top-end/fouled plugs. Try reducing fuel in this range","บล็อก":"Block","บันทึก":"Save","บันทึกตารางแมพ AF ที่เกจ":"Save the AF map table on the gauge","บันทึกแมพ":"Save map","บันทึกและรีสตาร์ท Wi-Fi":"Save and restart Wi-Fi","บันทึกแล้ว — เกจกำลังรีสตาร์ท Wi-Fi ในอีก 2–3 วินาที มือถือจะหลุดจากเกจ\nให้ไปที่ตั้งค่า Wi-Fi ของมือถือ แล้วต่อ ":"Saved — the gauge restarts Wi-Fi in 2–3 seconds and the phone will drop off.\\nGo to your phone's Wi-Fi settings and join ","บันทึกโลโก้ลงเกจแล้ว — จะแสดงตอนเปิดเครื่องครั้งถัดไป (กด \"ดูบนจอเกจ\" เพื่อดูเลย)":"Logo saved to the gauge — it shows at the next power-on (press \"Show on gauge screen\" to see it now)","บาง":"Lean","ปรับทัช 5 จุดที่ตัวเกจ (ตั้งค่า > DISPLAY > TOUCH) ; ถ้าปรับแล้วกดไม่ตรง กดนี่เพื่อกลับค่าโรงงาน":"Calibrate touch with 5 points on the gauge (Settings > DISPLAY > TOUCH); if taps are off after calibrating, press this to restore factory values","ปรับที่ตัวเกจ (บันทึกในเกจ)":"Adjust on the gauge (saved in the gauge)","ปัดความเร็ว":"Swipe speed","ปั๊มน้ำมัน":"Fuel pump","ปิด":"Off","ปิดผลลัพธ์":"Dismiss result","ปิดเพื่อหยุดสื่อสาร K-Line":"Turn off to stop K-Line communication","ปิดโหมดกลางวัน (เกจเปลี่ยนตาม)":"Turn off day mode (gauge follows)","ผสมบาง AF ":"Lean AF ","ผสมอยู่ในช่วงประหยัด/ลื่น (ประมาณ 13.2–16)":"Mixture is in the economy/smooth range (about 13.2–16)","พบ DTC ":"Found DTC ","พบรหัสความผิดปกติ ":"Fault codes found ","พบโมดูล":"Module found","พร้อม":"Ready","พร้อม · ออกตัวได้เลย":"Ready · go ahead and launch","พิมพ์รหัสผ่านใหม่อีกครั้ง":"Retype the new password","พื้นสว่าง อ่านง่ายกลางแดด — แอปและหน้าจอเกจเปลี่ยนพร้อมกัน":"Light background, easy to read in sunlight — the app and gauge screen switch together","พื้นหลัง":"Background","ฟ้าน้ำแข็ง":"Ice blue","ภาษาหน้าจอเกจ":"Gauge screen language","มือถือ":"Phone","ม่วง / ชมพู":"Purple / pink","ม่วงนีออน":"Neon purple","ยกเลิก":"Cancel","ยกเลิก (ก่อนลบเท่านั้น)":"Cancel (before erase only)","ยังไม่มีข้อมูลไล่รถ":"No run data yet","ยังไม่มีช่วงเร่งเต็ม":"No full-throttle pull yet","ยังไม่มีไฟล์ในเกจ":"No file on the gauge yet","ยังไม่ได้รับตารางจากเกจ":"Table not received from the gauge yet","ยังไม่ได้อ่านรหัส":"Codes not read yet","ยังไม่ได้อ่านรหัส (กด อ่านรหัส)":"Codes not read yet (press Read codes)","ยังไม่ได้เชื่อมต่อ":"Not connected","ยังไม่ได้เชื่อมต่อเกจ":"Gauge not connected","ยังไม่ได้เชื่อมต่อเกจ — จะบันทึกเมื่อมีข้อมูล":"Gauge not connected — will record when data arrives","ยังไม่ได้เชื่อมต่อเกจ — ต่อ Wi-Fi NAT-GAUGE ก่อน":"Gauge not connected — join the NAT-GAUGE Wi-Fi first","ยังไม่ได้เริ่มบันทึก (กด REC)":"Recording not started (press REC)","ยืดเต็ม":"Stretch","ยืนยัน":"Confirm","ยืนยันแฟลชจริงลงกล่อง ECU?\nห้ามปิดกุญแจ/ถอดสายจนกว่าจะเสร็จ":"Confirm a real flash to the ECU?\\nDo not turn the key off or unplug anything until it finishes","ยืนยันแฟลชจริงลงกล่อง ECU? ห้ามปิดกุญแจ/ถอดสายจนกว่าจะเสร็จ":"Confirm a real flash to the ECU? Do not turn the key off or unplug anything until it finishes","รหัส ECU":"ECU ID","รหัสผ่าน Wi-Fi ใหม่ (8–63 ตัว อังกฤษ/ตัวเลข/สัญลักษณ์)":"New Wi-Fi password (8–63 chars, letters/digits/symbols)","รหัสผ่านปัจจุบันของเกจ":"Gauge's current password","รหัสผ่านปัจจุบันไม่ถูกต้อง":"Current password is incorrect","รหัสผ่านใหม่ไม่ถูกต้อง (ต้อง 8–63 ตัว ใช้ตัวอังกฤษ/เลข/สัญลักษณ์)":"New password is invalid (must be 8–63 chars, letters/digits/symbols)","รอบที่เตือน":"Alert RPM","รอบสูงสุด ":"Max RPM ","รอบสูงสุดของวงรอบ":"Dial max RPM","รอบเกินจุดเปลี่ยนเกียร์ ":"RPM over shift point ","รอบเครื่อง (RPM)":"Engine speed (RPM)","รอบเครื่องยนต์":"Engine speed","รอบเดินเบา: AF แกว่ง (±":"Idle: AF swinging (±","รอบเดินเบา: นิ่งดี":"Idle: stable","รอสัญญาณ GPS…":"Waiting for GPS signal…","รอสัญญาณ…":"Waiting for signal…","ระยะ":"Dist","ระยะทริป":"Trip distance","รีเซ็ต ECU สำเร็จ":"ECU reset OK","รีเซ็ต MAX / ระยะทริป":"Reset MAX / trip distance","รีเซ็ต MAX / ระยะทริปแล้ว (เกจล้าง MAX ที่หน้า R4 ด้วย)":"MAX / trip distance reset (the gauge also clears MAX on page R4)","รีเซ็ตความเร็วสูงสุดแล้ว":"Top speed reset","รีเซ็ตค่า MAX แล้ว":"Peak values reset","รีเซ็ตทัช":"Reset touch","รีเซ็ตทัชหน้าจอเกจ":"Reset gauge touch","รีเซ็ตไม่สำเร็จ":"Reset failed","รุ่นรถ (วิธีอ่านอุณหภูมิเครื่อง ECT)":"Vehicle model (how engine temp ECT is read)","รูปจะถูกย่อเป็นขนาดจอเกจ (320×240) ในมือถือก่อนส่ง ใช้เวลาไม่กี่วินาที":"The image is shrunk to the gauge screen size (320×240) on the phone before sending; takes a few seconds","ลดเม็ดสี (Dither) ให้ภาพไล่สีเนียน":"Reduce colors (dither) for smoother gradients","ลบ":"Delete","ลบ DTC":"Clear DTC","ลบการไล่รถที่เก็บไว้ทั้งหมด?":"Delete all stored runs?","ลบการไล่รถนี้?":"Delete this run?","ลบทั้งหมด":"Delete all","ลบรหัสความผิดปกติ (DTC) ออกจาก ECU?":"Clear the fault codes (DTC) )NATHTML"
R"NATHTML(from the ECU?","ลบรหัสสำเร็จ":"Codes cleared OK","ลบรูปที่อัปโหลดและกลับไปใช้โลโก้เดิมของเฟิร์มแวร์?":"Delete the uploaded image and go back to the firmware's original logo?","ลบแล้ว":"Deleted","ลบไม่สำเร็จ":"Clear failed","ลบไม่สำเร็จ: ":"Clear failed: ","ลองใหม่":"Retry","ลากนิ้วเพื่อหมุน  •  แกนหน้า = RPM 1000→12000 , แกนข้าง = TPS 0→72.5  •  สูง = ":"Drag to rotate  •  front axis = RPM 1000→12000, side axis = TPS 0→72.5  •  height = ","ล็อกแล้ว":"Locked","ล็อกแล้ว · ":"Locked · ","ล็อกโหมดด่วน (โหมดเด้ง)":"Quick mode lock (bounce mode)","ล้าง DTC":"Clear DTC","ล้างตารางแมพที่เกจบันทึกไว้ทั้งหมด?":"Clear all map tables saved on the gauge?","ล้างทั้งหมด":"Clear all","ล้างผล":"Clear result","ล้างแมพ":"Clear map","ล้างแมพแล้ว":"Map cleared","วง AFR/RPM":"AFR/RPM ring","วงแหวน 3 วง":"Triple ring","ว่าง":"Idle","สถานะ":"Status","สถานะ ECU":"ECU status","สถานะ: ":"Status: ","สถานะเกจ":"Gauge status","สถานะเซ็นเซอร์ (Realtime)":"Sensor status (Realtime)","สมบูรณ์ / เหมาะสม":"Ideal / suitable","สรุปอาการ":"Symptom summary","สั่งต่อ ECU ใหม่":"Reconnect ECU command sent","สั่งเกจรีเซ็ตทัชแล้ว":"Gauge touch reset command sent","สั่งเกจเซฟแมพลงหน่วยความจำแล้ว":"Told the gauge to save the map to memory","สั่งเกจเซฟแมพแล้ว":"Told the gauge to save the map","สั่งเกจเด้งไปหน้า ":"Told the gauge to jump to page ","สั่งเกจแสดงหน้าบูตแล้ว":"Told the gauge to show the boot screen","สั่นเมื่อเตือน":"Vibrate on alert","สำรอง":"Spare","สีของวงรอบบนหน้า Home":"Ring colors on the Home page","สีถูกบันทึกลงเกจอัตโนมัติหลังแก้":"Colors are saved to the gauge automatically after editing","สีปกติ (เขียว)":"Normal color (green)","สีหน้าจอเกจ":"Gauge screen colors","สีหน้าจอเกจ (ธีม / กำหนดสีเอง)":"Gauge screen colors (theme / custom colors)","สีอันตราย (แดง)":"Danger color (red)","สีเตือน (เหลือง)":"Warning color (yellow)","ส่งซ้ำ":"Resend","ส่งออก CSV":"Export CSV","ส่งออกไม่ได้บนเครื่องนี้":"Cannot export on this device","ส้มอำพัน":"Amber orange","หนา":"Rich","หนา (AF ต่ำ)":"Rich (low AF)","หน่วยความจำว่างของเกจ":"Gauge free memory","หน้า R0 – R12 (เหมือนบนเกจ)":"Pages R0 – R12 (same as on the gauge)","เกจรอบ+การ์ด":"Tach + cards","รีเซ็ตทริปแล้ว":"Trip reset","รีเซ็ต RPM MAX แล้ว":"RPM MAX reset","หน้าแฟลชบนจอเกจจะขึ้นเองเฉพาะตอนกดแฟลชจากหน้านี้เท่านั้น":"The flash page on the gauge screen appears by itself only when you start a flash from this page","หยุด":"Stop","หยุดบันทึก (ข้อมูลสั้นเกินไป ไม่เก็บ)":"Recording stopped (data too short, not kept)","หยุดบันทึก — เก็บการไล่รถแล้ว":"Recording stopped — run saved","หยุดบันทึกอัตโนมัติ — เก็บการไล่รถแล้ว":"Recording auto-stopped — run saved","หยุดบันทึกอัตโนมัติเมื่อครบ":"Auto-stop recording when full","หยุดบันทึกแมพ (เกจเซฟลงหน่วยความจำ)":"Stop map recording (the gauge saves to memory)","หัวข้อ / ฟ้า":"Title / blue","หัวฉีด":"Injector","หัวฉีด (ms)":"Injector (ms)","หัวฉีด Duty (%)":"Injector duty (%)","หัวฉีด INJ":"Injector INJ","หาดาว":"Find sats","องศาจุดระเบิด":"Ignition angle","องศาลิ้นเร่ง":"Throttle angle","อยู่ในช่วงที่เหมาะกับการเร่งเต็ม (ประมาณ 11.5–13.8)":"In the range suited to full-throttle pulls (about 11.5–13.8)","ออกจากเต็มจอ":"Exit full screen","ออโต้":"Auto","ออโต้ (Giorno)":"Auto (Giorno)","อัตราอัปเดต":"Update rate","อัตราอ่าน ECU":"ECU read rate","อัตราเก็บข้อมูลขณะ REC":"Logging rate while REC","อัตโนมัติ":"Auto","อัตโนมัติ = โมดูล GPS > มือถือ > ECU":"Auto = GPS module > phone > ECU","อัปโหลดสำเร็จ":"Upload successful","อัปโหลดไปเกจ":"Upload to gauge","อัปโหลดไฟล์ ":"Upload file ","อัปโหลดไม่สำเร็จ: ":"Upload failed: ","อาจมีอาการสะอึก/เร่งไม่ขึ้น/ร้อน — เช็กรั่วอากาศ ท่อไอดี และค่าน้ำมันช่วงคันเร่งน้อย":"May cause hiccups/poor acceleration/overheating — check air leaks, intake tract and fuel values at light throttle","อุณหภูมิ":"Temperature","อุณหภูมิที่เตือน":"Alert temperature","อุณหภูมิสูงสุด":"Max temperature","อุณหภูมิสูงสุด ":"Max temperature ","อุณหภูมิเครื่อง":"Engine temperature","อุณหภูมิเครื่อง ECT/EOT (°C)":"Engine temperature ECT/EOT (°C)","อ่านรหัส":"Read codes","อ่านรหัสสำเร็จ":"Codes read OK","อ่านไม่สำเร็จ (ECU ไม่ตอบ)":"Read failed (ECU not responding)","เกจ A/F":"A/F gauge","เกจ R":"R gauge","เกจ R5–R12":"R5–R12 gauges","เกจกลม":"Round gauge","เกจกำลังรีสตาร์ท Wi-Fi อยู่ ลองใหม่อีกครั้ง":"The gauge is restarting Wi-Fi, try again","เกจกำลังแฟลช ECU อยู่ ลองใหม่ภายหลัง":"The gauge is flashing the ECU, try again later","เกจครึ่งวง":"Half-ring gauge","เกจบันทึก AF/INJ/IGT ตามรอบ×TPS ตลอดเวลา":"The gauge records AF/INJ/IGT by RPM×TPS all the time","เกจพร้อม":"Gauge ready","เกจหลัก":"Main gauge","เกจเตือนที่จอด้วย":"Also alert on the gauge screen","เกจเปลี่ยนเป็นโหมดกลางคืน":"Gauge switched to night mode","เกจเปลี่ยนเป็นโหมดกลางวัน":"Gauge switched to day mode","เกจเปิดมานาน":"Gauge uptime","เกจไม่ว่าง: ":"Gauge busy: ","เกียร์":"Gear","เกียร์ว่าง":"Neutral","เกี่ยวกับแอป":"About the app","เขียวมาโทริกซ์":"Matrix green","เครื่องยนต์":"Engine","เครื่องร้อน — ตรวจน้ำหล่อเย็น/น้ำมันเครื่อง พัดลม และอย่าเร่งต่อเนื่อง":"Engine overheating — check coolant/engine oil, fan, and avoid sustained hard acceleration","เครื่องร้อน! ":"Overheating! ","เฉลี่ย":"Average","เฉลี่ย ±":"Average ±","เชื่อมต่อเกจแล้ว · พื้นที่ว่างในเกจ ":"Gauge connected · free space on gauge ","เชื่อมต่อเกจไม่ได้":"Cannot connect to the gauge","เชื่อมต่อเกจไม่ได้ / การเชื่อมต่อขาดระหว่างอัปโหลด":"Cannot connect to the gauge / connection lost during upload","เชื่อมต่อเกจไม่ได้ — ตรวจว่าต่อ Wi-Fi ของเกจอยู่":"Cannot connect to the gauge — check that you are on the gauge's Wi-Fi","เชื่อมต่อเกจไม่ได้ — ต่อ Wi-Fi NAT-GAUGE แล้วหน้านี้จะต่อให้เอง":"Cannot connect to the gauge — join the NAT-GAUGE Wi-Fi and this page will reconnect by itself","เชื่อมต่อเกจไม่ได้ — ต่อ Wi-Fi ของเกจก่อน":"Cannot connect to the gauge — join the gauge's Wi-Fi first","เชื่อมต่อเกจไม่ได้ — ต่อ Wi-Fi ของเกจก่อน (ถ้าเฟิร์มแวร์เกจเป็นรุ่นเก่า ต้องอัปโหลดเฟิร์มแวร์ใหม่ก่อน)":"Cannot connect to the gauge — join the gauge's Wi-Fi first (if the gauge firmware is old, upload the new firmware first)","เชื่อมต่อเกจไม่ได้ — ต่อ Wi-Fi ของเกจแล้วหน้านี้จะต่อให้เอง":"Cannot connect to the gauge — join the gauge's Wi-Fi and this page will reconnect by itself","เชื่อมต่อแล้ว":"Connected","เชื่อมต่อใหม่":"Reconnect","เช็คซัมบล็อกนี้":"This block's checksum","เช็คซัมไฟล์ / CRC32":"File checksum / CRC32","เซฟ / ล้างตารางแมพที่เกจ":"Save / clear map tables on the gauge","เซฟแมพ":"Save map","เดินเบาไม่นิ่ง/สะดุด — ตรวจหัวเทียน หัวฉีด รั่วอากาศ และสายเซ็นเซอร์ O2":"Rough idle/stumbling — check spark plugs, injectors, air leaks and O2 sensor wiring","เด้ง M":"Bounce M","เตรียม ECU ล่วงหน้า":"Prepare ECU in advance","เตรียม ECU ล่วงหน้า (เร็วขึ้น ~11 วิ)":"Prepare ECU in advance (about 11 s faster)","เตรียม ECU ล่วงหน้า? ECU จะเข้าโหมดโปรแกรมและข้อมูลสดบนเกจหยุด ต้องกด 'เริ่มแฟลชจริง' ต่อภายใน ~90 วินาที (ถ้าไม่ได้แฟลชต้องปิดกุญแจ 10 วินาทีแล้วเปิดใหม่)":"Prepare the ECU in advance? The ECU enters program mode and live data on the gauge stops. You must press 'Start real flash' within ~90 seconds (if you don't flash, turn the key off for 10 seconds and back on)","เตรียมเลย":"Prepare now","เตรียมไม่สำเร็จ — ปิดกุญแจ 10 วิ แล้วเปิดใหม่":"Prepare failed — turn the key off for 10 s, then on again","เตรียมไม่ได้: ":"Cannot prepare: ","เตือนน้ำมันหนา (AF ต่ำ)":"Rich alert (low AF)","เตือนผสมบาง (AF สูง)":"Lean alert (high AF)","เตือนเครื่องร้อน":"Overheat alert","เตือนเปลี่ยนเกียร์":"Shift alert","เตือนแบตเตอรี่ต่ำ":"Low battery alert","เต็มจอ":"Fill","เต็มจอ (ครอป)":"Fill (crop)","เต็มจอ — แตะ 2 ครั้งเพื่อกลับ":"Full screen — double-tap to go back","เปลี่ยนชื่อ / รหัส Wi-Fi ของเกจ":"Change gauge Wi-Fi name / password","เปลี่ยนชื่อ Wi-Fi เป็น \"":"Change Wi-Fi name to \"","เปลี่ยนทุกกลุ่มแล้ว":"Changed all groups","เปลี่ยนเกียร์!":"Shift!","เปลี่ยนโลโก้สำเร็จ":"Logo changed","เปลี่ยนโลโก้หน้าบูตของเกจ":"Change the gauge boot logo","เปิดคันเร่งมาก: AF ":"Wide-open throttle: AF ","เปิดคันเร่งมาก: ผสมบาง (AF ":"Wide-open throttle: lean (AF ","เปิดคันเร่งมาก: ผสมหนา (AF ":"Wide-open thrott)NATHTML"
R"NATHTML(le: rich (AF ","เปิดรูปนี้ไม่ได้ (ลองรูป JPG / PNG)":"Cannot open this image (try JPG / PNG)","เปิดอ่าน ECU":"Enable ECU reading","เปิดโหมดกลางวัน (เกจเปลี่ยนตาม)":"Turn on day mode (gauge follows)","เมื่อกด \"บันทึก\" เกจจะรีสตาร์ท Wi-Fi และมือถือจะหลุด ให้ไปต่อ Wi-Fi ชื่อใหม่ในตั้งค่าของมือถือ แล้วเปิดแอปอีกครั้ง":"When you press \"Save\", the gauge restarts Wi-Fi and the phone will drop off. Join the new Wi-Fi name in your phone settings, then open the app again","เริ่ม/หยุด REC อัตโนมัติ":"Auto start/stop REC","เริ่มชดเชยมากกว่าปกติ ควรติดตามต่อ":"Trim starting to compensate more than normal; keep an eye on it","เริ่มซ้อม (ไม่ส่งเข้า ECU)":"Start dry run (nothing sent to ECU)","เริ่มบันทึก (REC)":"Start recording (REC)","เริ่มบันทึกแมพที่เกจ":"Start map recording on the gauge","เริ่มเซสชัน K-Line อีกครั้ง":"Restart the K-Line session","เริ่มเมื่อเครื่องติด หยุดเมื่อดับเกิน 10 วินาที":"Starts when the engine runs, stops after it has been off over 10 seconds","เริ่มแฟลชจริง":"Start real flash","เริ่มโซนสีแดงของวงรอบ":"Ring red zone start","เริ่มไม่ได้: ":"Cannot start: ","เลือกรูปใหม่":"Choose another image","เลือกโมเดลรถ / โปรโตคอล":"Choose vehicle model / protocol","เลือกให้ตรงกับรถ มีผลกับค่าอุณหภูมิ":"Choose to match your vehicle; affects temperature values","เวลา":"Time","เวลา / เหลือ":"Time / remaining","เวลาสูงสุดต่อรอบ":"Max time per run","เสียงบี๊บเมื่อเตือน":"Beep on alert","เส้นขอบรอง":"Secondary border","เส้นตาราง":"Grid lines","เห็นครบ (ขอบดำ)":"Fit all (black bars)","แจ้งเตือน (เตือนความร้อน/น้ำมันหนา)":"Alerts (heat / rich warnings)","แดงแข่ง":"Racing red","แตะ = ARM พร้อมออกตัว":"Tap = ARM, ready to launch","แตะเพื่อเลือกรูปจากมือถือ":"Tap to choose an image from the phone","แตะเพื่อเลือกไฟล์ .bin จากมือถือ":"Tap to choose a .bin file from the phone","แบต":"Batt","แบตเตอรี่":"Battery","แบตเตอรี่ (V)":"Battery (V)","แบตเตอรี่ต่ำ ":"Low battery ","แบตเตอรี่ต่ำสุด ":"Lowest battery ","แฟลช ECU":"Flash ECU","แฟลช ECU ผ่าน Wi-Fi":"Flash ECU over Wi-Fi","แฟลชเลย":"Flash now","แรงดันต่ำกว่า":"Voltage below","แรงดันต่ำขณะวิ่ง ตรวจชุดชาร์จ/แบตเตอรี่":"Low voltage while running — check the charging system/battery","แสดงการไล่รถที่เลือก":"Show the selected run","แสดงรหัสผ่าน":"Show password","แสดงเต็มจอ":"Show full screen","แหล่งความเร็ว":"Speed source","แหล่งความเร็ว (เกจและแอป)":"Speed source (gauge and app)","โปรโตคอล":"Protocol","โมดูล":"Module","โมดูล GPS":"GPS module","โมดูล GPS ที่เกจ (NEO-6M)":"GPS module on the gauge (NEO-6M)","โลโก้ที่เกจใช้อยู่":"Logo currently used on the gauge","โหมด ECU":"ECU mode","โหมด ECU (MMODE)":"ECU mode (MMODE)","โหมดกลางวัน":"Day mode","โหมดซ้อม":"Dry run","โหมดทดลอง":"Demo mode","โหมดเด้ง ":"Bounce mode ","ใช่":"Yes","ใช้ GPS มือถือวัดความเร็ว":"Use phone GPS for speed","ใช้อยู่":"In use","ใช้ไม่ได้ในหน้าเว็บนี้ (ต้องใช้แอป)":"Not available in this web page (use the app)","ใหม่":"New","ได้สัญญาณ":"Signal OK","ไทย":"Thai","ไฟ / อื่น ๆ":"Lights / other","ไฟล์นี้ไม่ใช่รูปภาพ":"This file is not an image","ไฟล์เป็นของกล่องรุ่นนี้ถูกต้องแล้ว":"The file matches this ECU model","ไฟล์ในเกจ: ":"File on gauge: ","ไฟล์ใหญ่เกิน 512 KB":"File larger than 512 KB","ไม่":"No","ไม่พบข้อมูลช่วงคันเร่ง ≥70% และรอบ >3000 — ลองเร่งช่วงที่ปลอดภัยแล้วบันทึกใหม่":"No data found at throttle ≥70% and RPM >3000 — try a safe pull and record again","ไม่พบรหัสความผิดปกติ":"No fault codes found","ไม่พบสัญญาณ GPS":"No GPS signal found","ไม่พบโมดูล":"Module not found","ไม่สำเร็จ":"Failed","ไม่สำเร็จ: ":"Failed: ","ไม่ให้จอมือถือดับขณะใช้งาน":"Keep the phone screen from sleeping while in use","ไม่ได้รับอนุญาต":"Not permitted","ไม่ได้เชื่อมต่อเกจ — ตรวจว่าต่อ Wi-Fi ":"Gauge not connected — check that you are on Wi-Fi ","ไล่รถ":"Run log","ไล่รถตามมอก & วิเคราะห์อาการ":"Run test (TIS standard) & symptom analysis","← ตั้งค่า":"← Settings","○ หยุดบันทึกแมพ":"○ Stop map recording","● กำลังบันทึกแมพที่เกจ":"● Recording map on the gauge","⚠ แฟลชผิดไฟล์/ไฟตกระหว่างเขียน อาจทำให้กล่องใช้ไม่ได้ ใช้กับกล่องรุ่นเดียวกับที่โปรแกรมแฟลชเดิมใช้":"⚠ Flashing the wrong file / power loss while writing can brick the ECU. Use only with the same ECU model your original flashing program uses","⚠ แฟลชผิดไฟล์/ไฟตกระหว่างเขียน อาจทำให้กล่องใช้ไม่ได้ ใช้ได้กับกล่องรุ่นเดียวกับที่โปรแกรมแฟลชเดิมใช้ (ตรวจ ID ในไฟล์ให้ตรงรุ่น)":"⚠ Flashing the wrong file / power loss while writing can brick the ECU. Use only with the same ECU model your original flashing program uses (check the ID in the file matches the model)","⚡ แฟลช ECU ผ่าน Wi-Fi":"⚡ Flash ECU over Wi-Fi","ต่อ Wi-Fi {0} แล้ว":"Connected via Wi-Fi {0}","ไฟล์ในการ์ด SD":"Files on SD card","ชื่อโฟลเดอร์ใหม่ (ภาษาไทย/อังกฤษได้)":"New folder name","ชื่อโฟลเดอร์ (ภาษาไทย/อังกฤษได้)":"Folder name"," และไฟล์ทั้งหมดข้างใน? กู้คืนไม่ได้ (ไฟล์ .bin: ":" and every file in it? This cannot be undone (.bin files: ","ไฟล์ที่เพิ่มตอนนี้จะเก็บในโฟลเดอร์นี้":"New files are stored in this folder","◀ กลับ":"◀ Back","โฟลเดอร์":"Folder","เปิด":"Open","ลบโฟลเดอร์":"Delete folder","ชื่อโฟลเดอร์ใหม่ (ภาษาอังกฤษ/ตัวเลข ไม่เกิน 40 ตัว)":"New folder name (English/digits, max 40)","สร้างโฟลเดอร์แล้ว":"Folder created","สร้างโฟลเดอร์ไม่สำเร็จ: ":"Could not create folder: ","ลบโฟลเดอร์ ":"Delete folder ","โฟลเดอร์นี้ไม่มีไฟล์ .bin":"No .bin files in this folder","📁 สร้างโฟลเดอร์":"📁 New folder","เพิ่มทั้งโฟลเดอร์":"Add a whole folder","แตะเพื่อเลือกไฟล์ .bin เก็บลงการ์ด SD (เลือกได้หลายไฟล์)":"Tap to choose .bin files to store on the SD card (multiple allowed)","เก็บลงการ์ดสำเร็จ ":"Stored on card: ","กำลังอ่านการ์ด…":"Reading card…","รีเฟรชรายการ":"Refresh list","ใช้ ":"Used "," ไฟล์ .bin":" .bin files","ยังไม่มีไฟล์ .bin ในการ์ด":"No .bin files on the card","  ·  อยู่ในเกจแล้ว":"  ·  loaded in gauge","เลือกแฟลช":"Select to flash","เปลี่ยนชื่อ":"Rename","ลบ":"Delete","คัดลอก ":"Copy "," เข้าเกจ? ไฟล์แฟลชเดิมในเกจจะถูกแทนที่ (ยังไม่แฟลชจนกว่าจะกดเริ่มแฟลช)":" to the gauge? The file currently in the gauge will be replaced (nothing is flashed until you press Start)","คัดลอก":"Copy","กำลังคัดลอกเข้าเกจ…":"Copying to gauge…","คัดลอกแล้ว — ใช้ขั้นตอน \"2 · เริ่มแฟลช\" ด้านล่าง (ซ้อมก่อนได้)":"Copied — use step \"2 · Start flashing\" below (dry run first if you like)","โหลดจาก SD: ":"Loaded from SD: ","คัดลอกไม่สำเร็จ: ":"Copy failed: ","ลบ ":"Delete "," ออกจากการ์ด SD? กู้คืนไม่ได้":" from the SD card? This cannot be undone","ลบแล้ว":"Deleted","ลบไม่สำเร็จ: ":"Delete failed: ","ชื่อใหม่ (ภาษาอังกฤษ/ตัวเลข ไม่เกิน 27 ตัว)":"New name (letters/digits, max 27 chars)","เปลี่ยนชื่อเป็น ":"Renamed to ","เปลี่ยนชื่อไม่สำเร็จ: ":"Rename failed: ","ไฟล์ว่าง":"Empty file","เก็บลงการ์ด SD แล้ว: ":"Stored on SD card: ","กำลังอัปโหลดลงการ์ด SD…":"Uploading to SD card…","ล้างไฟล์ในเกจ":"Clear file on gauge","ล้างไฟล์":"Clear file","ล้างไฟล์ในเกจแล้ว":"File on gauge cleared","ล้างไฟล์ไม่สำเร็จ":"Could not clear the file","ล้างไฟล์ที่อยู่ในเกจ? ต้องอัปโหลดใหม่ก่อนแฟลชครั้งต่อไป":"Clear the file on the gauge? Upload again before the next flash."};
const FW_TH = {"FOLDER NOT EMPTY":"โฟลเดอร์ยังไม่ว่าง ลบไฟล์ข้างในก่อน","FOLDER NOT FOUND":"ไม่พบโฟลเดอร์","CANNOT CREATE FOLDER":"สร้างโฟลเดอร์ไม่ได้","USE ENGLISH FOLDER NAME":"ชื่อโฟลเดอร์ใช้ภาษาอังกฤษ/ตัวเลข","IDLE":"ว่าง","PREPARE":"เตรียม","ERASE":"ลบ","WRITE":"เขียน","FINISH":"ปิดงาน","DONE":"เสร็จ","ERROR":"ผิดพลาด","ABORTED":"ยกเลิก","FLASH ECU":"แฟลช ECU","BLOCK":"บล็อก","TIME":"เวลา","CLOSE":"ปิด","DRY RUN":"โหมดซ้อม","START OFFSET":"จุดเริ่ม (Offset)","CHECKSUM  CRC32":"เช็คซัม  CRC32","ADDR  BLOCK CK":"ที่อยู่  เช็คบล็อก","FILE  FILE ID":"ไฟล์  รหัสไฟล์","RETRY  ECU STATUS":"ส่งซ้ำ  สถานะ ECU","READY - START FROM PHONE":"พร้อม - สั่งเริ่มจากมือถือ","NO FILE - UPLOAD FROM PHONE":"ไม่มีไฟล์ - อัปโหลดจากมือถือ","DO NOT POWER OFF":"ห้ามปิดเครื่อง","PHONE: Wi-Fi > 192.168.4.1/flash":"มือถือ: ต่อ Wi-Fi > 192.168.4.1/flash","1  ECU MATCH":"1  ตรงกับ ECU","2  XML TABLE":"2  ตาราง XML","0  LED METER":"0  มิเตอร์ LED","AFR = 20 - 0.17857 x BYTE":"AFR = 20 - 0.17857 x ไบต์","O2 0-1.5 V (LED METER)":"O2 0-1.5 V (มิเตอร์ LE)NATHTML"
R"NATHTML(D)","1 JOIN WI-FI":"1 ต่อ Wi-Fi","2 OPEN APP":"2 เปิดแอป","QR ERROR":"QR ผิดพลาด","AUTO GIORNO":"ออโต้ Giorno","REC ON":"บันทึก: เปิด","INJ TABLE":"ตาราง INJ","AF TABLE":"ตาราง AF","IGT TABLE":"ตาราง IGT","RECORDING ALL MAPS":"กำลังบันทึกทุกแมพ","NO DATA":"ไม่มีข้อมูล","READING":"กำลังอ่าน","READING...":"กำลังอ่าน...","PEAK":"พีค","STATUS":"สถานะ","UNKNOWN (see manual)":"ไม่ทราบ (ดูคู่มือ)","MAP LOW":"MAP ต่ำ","MAP HIGH":"MAP สูง","ECT LOW":"ECT ต่ำ","ECT HIGH":"ECT สูง","TPS LOW":"TPS ต่ำ","TPS HIGH":"TPS สูง","IAT LOW":"IAT ต่ำ","IAT HIGH":"IAT สูง","SPEED SENSOR":"เซนเซอร์ความเร็ว","INJECTOR #1":"หัวฉีด #1","BANK ANGLE LOW":"มุมล้มต่ำ","BANK ANGLE":"เซนเซอร์มุมล้ม","OVER HEATING":"เครื่องร้อนเกิน","MAP SENSOR":"เซนเซอร์ MAP","MAP PERFORMANCE":"สมรรถนะ MAP","BARO SENSOR":"เซนเซอร์ BARO","ECT SENSOR":"เซนเซอร์ ECT","TPS SENSOR":"เซนเซอร์ TPS","IAT SENSOR":"เซนเซอร์ IAT","CMP SIGNAL":"สัญญาณ CMP","CKP SIGNAL":"สัญญาณ CKP","O2 SENSOR":"เซนเซอร์ O2","O2 HEATER":"ฮีตเตอร์ O2","SERIAL COMM":"การสื่อสารอนุกรม","IGN COIL #1":"คอยล์จุดระเบิด #1","BUSY":"ไม่ว่าง","FAILED":"ล้มเหลว","STARTING":"กำลังเริ่ม","NO FILE":"ไม่มีไฟล์","NOT ENOUGH RAM":"หน่วยความจำไม่พอ","BAD RANGE / EMPTY":"ช่วงข้อมูลผิด / ว่าง","BAD RANGE / EMPTY FILE":"ช่วงข้อมูลผิด / ไฟล์ว่าง","BATTERY LOW (<9.5V)":"แบตต่ำ (<9.5V)","ENGINE MUST BE OFF":"ต้องดับเครื่องยนต์ก่อน","ECU ID NOT READ (CONNECT FIRST)":"ยังไม่ได้อ่านรหัส ECU (ต่อก่อน)","ECU NOT IN FLASH LIST":"ECU ไม่อยู่ในรายการแฟลช","START 0x0 ECU NOT SUPPORTED YET":"ECU เริ่ม 0x0 ยังไม่รองรับ","ECU FLASH SIZE UNCONFIRMED":"ยังไม่ยืนยันขนาดแฟลช ECU","NEED 64KB FILE @ START 8000":"ต้องใช้ไฟล์ 64KB เริ่มที่ 8000","ECU ARMED - START REAL FLASH OR IGN OFF":"ECU เตรียมแล้ว - เริ่มแฟลชจริงหรือปิดกุญแจ","ARM EXPIRED - IGN OFF 10s THEN ON":"หมดเวลาเตรียม - ปิดกุญแจ 10 วิ แล้วเปิด","ARMING - UNLOCK ECU":"กำลังเตรียม - ปลดล็อก ECU","ARMED - PRESS START":"เตรียมแล้ว - กดเริ่ม","CONNECT (DRY)":"ต่อ (ซ้อม)","ERASE (DRY)":"ลบ (ซ้อม)","WRITING (DRY)":"เขียน (ซ้อม)","FINALIZE (DRY)":"ปิดงาน (ซ้อม)","DRY RUN OK - NOTHING SENT":"ซ้อมสำเร็จ - ไม่ได้ส่งอะไร","FILE OUT OF ECU RANGE (OFFSET/BASE?)":"ไฟล์เกินช่วง ECU (Offset/Base?)","CONNECT ECU":"กำลังต่อ ECU","ERASING... WAIT":"กำลังลบ... รอ","WRITING":"กำลังเขียน","WAIT ECU RESTART":"รอ ECU รีสตาร์ท","DONE - IGN OFF 10s THEN ON":"เสร็จ - ปิดกุญแจ 10 วิ แล้วเปิด","DONE - IGN OFF 10s THEN ON (NO STATUS REPLY)":"เสร็จ - ปิดกุญแจ 10 วิ แล้วเปิด (ไม่มีสถานะตอบกลับ)","ABORTED (ECU NOT ERASED)":"ยกเลิก (ECU ยังไม่ถูกลบ)","NO ECU REPLY (CHECK K-LINE)":"ECU ไม่ตอบ (เช็คสาย K-Line)","FINALIZE FAILED (DATA WRITTEN)":"ปิดงานไม่สำเร็จ (เขียนข้อมูลแล้ว)","ECU not connected":"ยังไม่ได้ต่อ ECU","Reading codes...":"กำลังอ่านรหัส...","Clearing codes...":"กำลังลบรหัส...","Codes cleared OK":"ลบรหัสสำเร็จ","Clear failed":"ลบไม่สำเร็จ","Resetting ECU...":"กำลังรีเซ็ต ECU...","ECU reset OK":"รีเซ็ต ECU สำเร็จ","Reset failed":"รีเซ็ตไม่สำเร็จ","Read failed (no ECU reply)":"อ่านไม่สำเร็จ (ECU ไม่ตอบ)","NOT CONFIRMED":"ยังไม่ได้ยืนยัน","UPLOAD FAILED (TOO BIG / FS FULL?)":"อัปโหลดไม่สำเร็จ (ไฟล์ใหญ่เกิน / หน่วยความจำเต็ม?)","UPLOAD FAILED (WRONG SIZE / FS FULL?)":"อัปโหลดไม่สำเร็จ (ขนาดไม่ตรง / หน่วยความจำเต็ม?)","BUSY (FLASHING ECU)":"ไม่ว่าง (กำลังแฟลช ECU)","ERR":"ผิดพลาด","Bank Angle Sensor Low":"เซนเซอร์มุมล้ม ต่ำ","ECU Memory (EPROM) Error":"หน่วยความจำ ECU (EPROM) ผิดพลาด","Engine Coolant Temp Sensor Circuit High":"วงจรเซนเซอร์อุณหภูมิน้ำหล่อเย็น สูง","Engine Coolant Temp Sensor Circuit Low":"วงจรเซนเซอร์อุณหภูมิน้ำหล่อเย็น ต่ำ","Idle Air Control Valve (IACV)":"วาล์วควบคุมอากาศรอบเดินเบา (IACV)","Injector #1 Circuit":"วงจรหัวฉีด #1","Intake Air Temp Sensor Circuit High":"วงจรเซนเซอร์อุณหภูมิอากาศไอดี สูง","Intake Air Temp Sensor Circuit Low":"วงจรเซนเซอร์อุณหภูมิอากาศไอดี ต่ำ","MAP Sensor Circuit High":"วงจรเซนเซอร์ MAP สูง","MAP Sensor Circuit Low":"วงจรเซนเซอร์ MAP ต่ำ","Over Heating":"เครื่องร้อนเกิน","Throttle Position Sensor Circuit High":"วงจรเซนเซอร์ตำแหน่งลิ้นเร่ง สูง","Throttle Position Sensor Circuit Low":"วงจรเซนเซอร์ตำแหน่งลิ้นเร่ง ต่ำ","Vehicle Speed Sensor":"เซนเซอร์ความเร็วรถ","NO SD CARD":"ไม่พบการ์ด SD","SD BUSY":"SD ไม่ว่าง (ลองใหม่)","SD READ ERROR":"อ่านการ์ด SD ไม่ได้","BAD NAME":"ชื่อไฟล์ไม่ถูกต้อง","FILE NOT FOUND":"ไม่พบไฟล์","DELETE FAILED":"ลบไม่สำเร็จ","RENAME FAILED":"เปลี่ยนชื่อไม่สำเร็จ","NAME ALREADY EXISTS":"มีชื่อนี้อยู่แล้ว","EMPTY FILE":"ไฟล์ว่าง","FILE TOO BIG (>512KB)":"ไฟล์ใหญ่เกิน 512 KB","GAUGE STORAGE ERROR":"หน่วยเก็บของเกจผิดพลาด","COPY TO GAUGE FAILED":"คัดลอกเข้าเกจไม่สำเร็จ","BAD FILE (NOT AN ECU ROM?)":"ไฟล์ไม่ใช่รอมของ ECU?","CANNOT CREATE FILE":"สร้างไฟล์ในการ์ดไม่ได้","UPLOAD ABORTED":"อัปโหลดถูกยกเลิก","WRITE FAILED (TOO BIG OR CARD FULL)":"เขียนไม่สำเร็จ (ไฟล์ใหญ่เกินหรือการ์ดเต็ม)"};
const FW_PAT = [["UNLOCK - WAIT ECU *","ปลดล็อก - รอ ECU *"],["UNLOCK FAILED (*)","ปลดล็อกไม่สำเร็จ (*)"],["PREP FAILED * - RETRY","เตรียมไม่สำเร็จ * - ลองใหม่"],["STAGE * NOT REACHED","ไปไม่ถึงขั้น *"],["BLOCK * FAILED - REFLASH NOW","บล็อก * ล้มเหลว - แฟลชซ้ำทันที"],["FINALIZING *","กำลังปิดงาน *"],["Read OK: *","อ่านสำเร็จ: *"],["ERROR * PX","ผิดพลาด * พิกเซล"],["O2 BYTE *","ไบต์ O2 *"],["NOW  *","ตอนนี้  *"],["*  RECOVERY OK","*  กู้คืนสำเร็จ"],["*  RECOVERY ERR","*  กู้คืนผิดพลาด"]];
const UI_TH = {"Battery":"แบตเตอรี่","Fuel Pump":"ปั๊มน้ำมัน","Sensors":"เซนเซอร์","Fuel Trim":"ค่าชดเชยน้ำมัน (Fuel Trim)","Home":"หน้าหลัก","GPS Speed":"ความเร็ว GPS","TPS Graph":"กราฟ TPS","RPM Graph":"กราฟ RPM","O2 Graph":"กราฟ O2","O2 Sensor":"เซนเซอร์ O2","AF Map":"แมพ AF","AF Table":"ตาราง AF","3D Map":"แมพ 3 มิติ","ONLINE":"ออนไลน์","IDLE":"ว่าง","MODE":"โหมด","PEAK":"พีค","ECU : Offline":"ECU : ออฟไลน์","ECU : Online":"ECU : ออนไลน์"};
function T(s) { if (LANG !== "en") return s; const v = I18N_EN[s]; return v === undefined ? s : v; }
function FW(s) {
  if (LANG !== "th" || !s || typeof s !== "string") return s;
  const v = FW_TH[s]; if (v !== undefined) return v;
  for (const p of FW_PAT) {
    const i = p[0].indexOf("*"), pre = p[0].slice(0, i), suf = p[0].slice(i + 1);
    if (s.length >= pre.length + suf.length && s.startsWith(pre) && s.endsWith(suf)) {
      const mid = s.slice(pre.length, s.length - suf.length), j = p[1].indexOf("*");
      return p[1].slice(0, j) + FWMID(mid) + p[1].slice(j + 1);
    }
  }
  return s;
}
function FWMID(m) { return m.replace(/\bnow\b/g, "ปัจจุบัน").replace(/\bhistory\b/g, "ประวัติ"); }
function i18nSet(l) {                                     // เปลี่ยนภาษาทั้งระบบ : แอป + เกจ แล้วโหลดหน้าใหม่ให้ทุกอย่างวาดใหม่เป็นภาษาเดียวกัน
  const v = l === "en" ? "en" : "th";
  try { localStorage.setItem("nat.lang", v); localStorage.setItem("nat.gl", v === "th" ? "1" : "0"); localStorage.setItem("nat.pend", "1"); } catch (e) {}
  if (typeof send === "function" && typeof S !== "undefined" && S.link === "on" && send("P lang " + (v === "th" ? 1 : 0))) { try { localStorage.removeItem("nat.pend"); } catch (e) {} }
  setTimeout(() => location.reload(), 350);
}
function i18nFromGauge(gl) {                              // เรียกเมื่อได้สถานะเกจ : gl = 0 EN / 1 TH
  let seen = null, pend = null;
  try { seen = localStorage.getItem("nat.gl"); pend = localStorage.getItem("nat.pend"); } catch (e) {}
  if (pend) { if (typeof send === "function") send("P lang " + (LANG === "th" ? 1 : 0)); try { localStorage.removeItem("nat.pend"); localStorage.setItem("nat.gl", LANG === "th" ? "1" : "0"); } catch (e) {} return; }
  if (seen === null) { try { localStorage.setItem("nat.gl", String(gl)); } catch (e) {} return; }     // ครั้งแรก : จำค่าเกจไว้เฉย ๆ ไม่เปลี่ยนภาษาแอป
  if (+seen === gl) return;
  const nl = gl ? "th" : "en";
  try { localStorage.setItem("nat.gl", String(gl)); } catch (e) {}
  if (nl !== LANG) { try { localStorage.setItem("nat.lang", nl); } catch (e) {} location.reload(); }
}
/* แปลข้อความใน HTML (โหมด EN) : ข้อความ + aria-label/placeholder/title ; ดักข้อความที่ถูกเพิ่มภายหลังด้วย */
const I18N_TH = /[\u0E00-\u0E7F]/;
function i18nNode(n) {
  if (n.nodeType === 3) {
    const )NATHTML"
R"NATHTML(v = n.nodeValue;
    if (LANG === "en") { if (!I18N_TH.test(v)) return; const k = v.trim(), e = I18N_EN[k]; if (e !== undefined) n.nodeValue = v.replace(k, e); }
    else { const k = v.trim(), e = UI_TH[k]; if (e !== undefined) n.nodeValue = v.replace(k, e); }     // โหมด TH : ป้ายอังกฤษทั่วไปของแอป -> ไทย (คำเทคนิค RPM/TPS/AFR คงเดิม)
  } else if (n.nodeType === 1) {
    if (LANG === "en") for (const a of ["aria-label", "placeholder", "title", "alt"]) { const v = n.getAttribute(a); if (v && I18N_TH.test(v)) { const e = I18N_EN[v.trim()]; if (e !== undefined) n.setAttribute(a, e); } }
    const tg = n.nodeName; if (tg === "SCRIPT" || tg === "STYLE") return;
    for (let c = n.firstChild; c; c = c.nextSibling) i18nNode(c);
  }
}
function i18nBoot() {
  document.documentElement.lang = LANG;
  document.title = T(document.title);
  i18nNode(document.body);
  new MutationObserver(ms => { for (const m of ms) { m.addedNodes.forEach(i18nNode); if (m.type === "characterData") i18nNode(m.target); } })
    .observe(document.body, { childList: true, subtree: true, characterData: true });
}

/* ============================================================
   NAT Racing app — แกนหลัก : ค่าตั้ง, การเชื่อมต่อเกจ, จำลอง, GPS, บันทึก, แจ้งเตือน
   เกจส่งมาแต่ T("ค่า") (JSON ผ่าน WebSocket) ; หน้าจอทั้งหมดวาดบนมือถือเอง
   ============================================================ */
"use strict";
const $ = (s, r) => (r || document).querySelector(s);
const $$ = (s, r) => Array.from((r || document).querySelectorAll(s));
const clamp = (v, a, b) => v < a ? a : v > b ? b : v;
const isNum = v => typeof v === "number" && isFinite(v);
const LS = {
  get(k) { try { return localStorage.getItem(k); } catch (e) { return null; } },
  set(k, v) { try { localStorage.setItem(k, v); return true; } catch (e) { return false; } },
  del(k) { try { localStorage.removeItem(k); } catch (e) {} }
};
const QS = new URLSearchParams(location.search);

/* ---------- ไอคอน (SVG เส้น) ---------- */
const IC = {
  image: '<rect x="3" y="4.5" width="18" height="15" rx="2.4" stroke-width="2.2"/><circle cx="8.6" cy="9.6" r="1.7" fill="currentColor" stroke="none"/><path d="M3.6 17.5l5-5 3.6 3.6 3-3 5.2 5" stroke-width="2.2"/>',
  back2: '<path d="M12 5l-7 7 7 7M21 5l-7 7 7 7" stroke-width="2.8"/>',
  chev: '<path d="M9 5l7 7-7 7" stroke-width="2.4"/>',
  home: '<path d="M2.5 11.5L12 3l9.5 8.5" stroke-width="2.4"/><path d="M5 10.5V21h5v-6h4v6h5V10.5L12 4z" fill="currentColor" stroke="none"/>',
  bars: '<path d="M5 20v-8M10 20V7M15 20v-6M20 20V4" stroke-width="3.6"/>',
  warn: '<path d="M12 2.8L1.8 20.8h20.4z" fill="currentColor" stroke="currentColor" stroke-width="1.6"/><path d="M12 9v6M12 17.7v.3" stroke="#fff" stroke-width="2.4"/>',
  pulse: '<path d="M1.5 12.5h5l2.2-6.5 4 12.5 3-9 1.6 3H22.5" stroke-width="2.2"/>',
  car: '<path d="M3.5 14.5l2-6c.3-1 1.2-1.7 2.3-1.7h8.4c1.1 0 2 .7 2.3 1.7l2 6" stroke-width="2"/><rect x="2.5" y="13.5" width="19" height="6" rx="2.2" fill="currentColor" stroke="none"/><circle cx="7" cy="16.5" r="1.4" fill="#000" stroke="none"/><circle cx="17" cy="16.5" r="1.4" fill="#000" stroke="none"/><path d="M5 21v1.5M19 21v1.5" stroke-width="2.4"/>',
  gear: '<circle cx="12" cy="12" r="6.6" stroke-width="3.2"/><circle cx="12" cy="12" r="2.4" fill="currentColor" stroke="none"/><path d="M12 1.8v3M12 19.2v3M1.8 12h3M19.2 12h3M4.8 4.8l2.1 2.1M17.1 17.1l2.1 2.1M19.2 4.8l-2.1 2.1M6.9 17.1l-2.1 2.1" stroke-width="3.4"/>',
  sliders: '<path d="M3 6h18M3 12h18M3 18h18" stroke-width="2"/><rect x="14" y="3.6" width="4" height="4.8" rx="1" fill="currentColor"/><rect x="6" y="9.6" width="4" height="4.8" rx="1" fill="currentColor"/><rect x="12" y="15.6" width="4" height="4.8" rx="1" fill="currentColor"/>',
  wifi: '<path d="M2 9a14.5 14.5 0 0120 0M5.2 12.6a10 10 0 0113.6 0M8.5 16.2a5.2 5.2 0 017 0" stroke-width="2.4"/><circle cx="12" cy="19.6" r="1.6" fill="currentColor" stroke="none"/>',
  bell: '<path d="M5.5 17.5V11a6.5 6.5 0 0113 0v6.5l2 2h-17z" fill="currentColor" stroke="none"/><path d="M9.5 21.4a2.6 2.6 0 005 0" stroke-width="2.2"/><path d="M12 2.3v1.6" stroke-width="2.2"/>',
  info: '<circle cx="12" cy="12" r="10.4" fill="currentColor" stroke="none"/><path d="M12 10.6v6.4M12 7v.5" stroke="#fff" stroke-width="2.6"/>',
  sat: '<g transform="rotate(-45 12 12)"><rect x="9.3" y="8.6" width="5.4" height="6.8" rx="1" fill="currentColor"/><rect x="1.6" y="8.6" width="6" height="6.8" rx=".6"/><rect x="16.4" y="8.6" width="6" height="6.8" rx=".6"/><path d="M7.6 12h1.7M14.7 12h1.7M12 8.6V6" /></g><path d="M5 19.5a7 7 0 004.4 1.6M3 16.3a10 10 0 007 5" stroke-width="1.6" opacity=".8"/>',
  fuel: '<rect x="4" y="3" width="10" height="18" rx="1.8" fill="currentColor" stroke="none"/><rect x="6.2" y="5.6" width="5.6" height="4" fill="#000" stroke="none"/><path d="M14 9h3l2.4 2.4V18a1.7 1.7 0 003.4 0V9.2l-3.4-3.4" stroke-width="2"/><path d="M3 21.5h12" stroke-width="2"/>',
  tps: '<path d="M2.8 16.5a9.4 9.4 0 0118.4 0" stroke-width="2.4"/><path d="M12 16.5l4.4-6.4" stroke-width="2.8"/><circle cx="12" cy="16.5" r="2" fill="currentColor"/><path d="M5.6 11.8l1.4 1M12 7v1.6M18.4 11.8l-1.4 1" stroke-width="1.8"/>',
  map: '<path d="M3 18.5a9.5 9.5 0 1118 0" stroke-width="2.6"/><path d="M12 18.5l5.2-6" stroke-width="2.8"/><circle cx="12" cy="18.5" r="2" fill="currentColor"/><path d="M5 13l1.6 1M8.5 8.4l1 1.5M15.5 8.4l-1 1.5" stroke-width="1.8"/>',
  therm: '<path d="M9.5 14.2V5a2.5 2.5 0 015 0v9.2a4.6 4.6 0 11-5 0z" stroke-width="2.2"/><circle cx="12" cy="17.6" r="2.6" fill="currentColor" stroke="none"/><path d="M12 8v9" stroke-width="2.4"/><path d="M17.4 5.5h3M17.4 8.5h2" stroke-width="1.8"/>',
  plug: '<path d="M10.6 2L4.5 13.6h5.6L8.6 22l10-13.4h-6z" fill="currentColor" stroke="none"/>',
  inj: '<rect x="7.4" y="2.6" width="9.2" height="5.4" rx="1" fill="currentColor" stroke="none"/><path d="M9 8v6.4L12 20l3-5.6V8" fill="currentColor" stroke="none"/><path d="M12 20.6V23" stroke-width="2.4"/><path d="M3.5 5h3.4M17.1 5h3.4" stroke-width="2.4"/>',
  chip: '<rect x="6" y="6" width="12" height="12" rx="1.6" stroke-width="2.2"/><rect x="9.6" y="9.6" width="4.8" height="4.8" fill="currentColor" stroke="none"/><path d="M9 2.4v3.4M15 2.4v3.4M9 18.2v3.4M15 18.2v3.4M2.4 9h3.4M2.4 15h3.4M18.2 9h3.4M18.2 15h3.4" stroke-width="2"/>',
  flag: '<path d="M3.5 22V2.5" stroke-width="2.4"/><path d="M4.5 3.5h16v11.5h-16z" stroke-width="1.6"/><path d="M4.5 3.5h4v3.8h-4zM12.5 3.5h4v3.8h-4zM8.5 7.3h4v3.9h-4zM16.5 7.3h4v3.9h-4zM4.5 11.2h4v3.8h-4zM12.5 11.2h4v3.8h-4z" fill="currentColor" stroke="none"/>',
  dial: '<path d="M2.6 18.4a9.8 9.8 0 1118.8 0" stroke-width="2.4"/><path d="M12 18.4l4.6-6.6" stroke-width="2.8"/><circle cx="12" cy="18.4" r="1.9" fill="currentColor"/><path d="M4.4 12.4l1.5.8M12 6.6v1.6M19.6 12.4l-1.5.8" stroke-width="1.8"/>',
  pin: '<path d="M12 21.5s-7-6.1-7-11.7a7 7 0 0114 0c0 5.6-7 11.7-7 11.7z" stroke-width="2.2"/><circle cx="12" cy="9.8" r="2.7" stroke-width="2"/>',
  nav: '<path d="M2.5 11.2L21.5 2.5l-8.7 19-2.2-8.1z" fill="currentColor" stroke="none"/>',
  trash: '<path d="M3.5 6.5h17M9 6.5V3.5h6v3M5.7 6.5l1 14.3h10.6l1-14.3M10 10.5v6.5M14 10.5v6.5" stroke-width="2"/>',
  check: '<path d="M3.5 12.4l5.6 5.6L20.5 6" stroke-width="3.6"/>',
  refresh: '<path d="M20 11.5A8 8 0 006.4 6.2L4 8.6M4 3.8v5h5M4 12.5a8 8 0 0013.6 5.3L20 15.4M20 20.2v-5h-5" stroke-width="2.2"/>',
  rec: '<circle cx="12" cy="12" r="6.4" fill="currentColor" stroke="none"/>',
  sun: '<circle cx="12" cy="12" r="4.6" fill="currentColor" stroke="none"/><path d="M12 2.4v2.6M12 19v2.6M2.4 12H5M19 12h2.6M5.2 5.2l1.9 1.9M16.9 16.9l1.9 1.9M18.8 5.2l-1.9 1.9M7.1 16.9l-1.9 1.9" stroke-width="2.2"/>'
};
function svgIcon(n) { return '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-linecap="round" stroke-linejoin="round" stroke-width="2">' + (IC[n] || "") + "</svg>"; }
function injectIcons(root) { $$("[data-ic]", root).forEach(e => { if (!e.dataset.done) { e.innerHTML = svgIcon(e.dataset.ic); e.dataset.done = 1; if (e.tagName === )NATHTML"
R"NATHTML("SPAN") e.style.display = "inline-flex"; } }); }

/* ---------- ค่าตั้งของแอป (จำในมือถือ) ---------- */
const DEF = {
  ip: "", gps: true, wake: true,
  redStart: 8500, rpmMax: 11000,
  vib: true, beep: true,
  afLeanOn: true, afLean: 16.5, afRichOn: true, afRich: 11.0, battOn: true, battLow: 11.8,
  logHz: 2, logMax: 20, autoRec: false,
  day: false
};
let cfg = Object.assign({}, DEF);
try { Object.assign(cfg, JSON.parse(LS.get("nat.cfg") || "{}")); } catch (e) {}
const STILL = QS.get("still") === "1";                 // โหมดภาพนิ่ง (ใช้ทำภาพตัวอย่าง)
function saveCfg() { LS.set("nat.cfg", JSON.stringify(cfg)); }
if (QS.get("day") === "1") cfg.day = true;
if (QS.get("day") === "0") cfg.day = false;
/* ---------- โหมดกลางวัน : สลับคลาส body.day (สีทั้งหมดอยู่ใน app.css) ; ตัวเลข/กราฟที่ตั้งสีด้วย JS ผ่าน dc() ---------- */
const DAYMAP = { "#fff": "#0b1626", "#ffffff": "#0b1626", "#cfd8ea": "#2a3a55", "#ffe500": "#a87c00", "#ffd400": "#a87c00", "#ffdd01": "#a87c00", "#2cf53a": "#0b9a22", "#36f902": "#0b9a22", "#7dffb0": "#12a057",
  "#39cdfc": "#0a86b8", "#2d8cff": "#0a5fd0", "#37dbff": "#0a86b8", "#ff9a1f": "#cc6a00", "#ff7a00": "#cc6a00", "#ffd0a0": "#bf7a2a", "#ff1a1a": "#d60f22", "#ff2a3a": "#d60f22", "#ff3b3b": "#d60f22", "#6b7c96": "#7a8aa3", "#5c6b82": "#8190a8" };
const dc = c => (cfg.day && DAYMAP[c]) || c;
function applyDay() {
  document.body.classList.toggle("day", !!cfg.day);
  const m = document.querySelector('meta[name="theme-color"]'); if (m) m.setAttribute("content", cfg.day ? "#eef3fb" : "#000000");
  const sw = document.getElementById("daySw"); if (sw) sw.classList.toggle("on", !!cfg.day);
  try { for (const k in cache) cache[k].c = null; } catch (e) {}                  // ให้ตัวเลขที่ตั้งสีไว้ ถูกใส่สีใหม่ตามโหมด
  S.dirty = true;
}

/* โหมดกลางวัน : แอปกับเกจเปลี่ยนพร้อมกัน (แอปสั่ง "P day 0|1" ; เกจรายงาน "day" กลับมาในสถานะ) */
const DAYSYNC = { guard: 0, seen: null };
function setDay(on, fromGauge) {
  on = !!on; cfg.day = on; saveCfg(); applyDay();
  if (!fromGauge) { DAYSYNC.guard = performance.now() + 3000; if (S.st) S.st.day = on ? 1 : 0; DAYSYNC.seen = on ? 1 : 0; send("P day " + (on ? 1 : 0)); }
  S.dirty = true;
}
function daySyncFromGauge(st) {                          // เรียกทุกครั้งที่ได้สถานะจากเกจ
  if (st.day == null) return;
  const gd = st.day ? 1 : 0;
  if (performance.now() < DAYSYNC.guard) return;         // เพิ่งสั่งเอง รอให้เกจตอบรับก่อน
  if (DAYSYNC.seen == null) { DAYSYNC.seen = gd; if (gd !== (cfg.day ? 1 : 0)) send("P day " + (cfg.day ? 1 : 0)); return; }   // เพิ่งต่อ : ใช้ค่าของแอปเป็นหลัก
  if (gd !== DAYSYNC.seen) { DAYSYNC.seen = gd; if (gd !== (cfg.day ? 1 : 0)) { setDay(!!gd, true); toast(gd ? T("เกจเปลี่ยนเป็นโหมดกลางวัน") : T("เกจเปลี่ยนเป็นโหมดกลางคืน")); } }   // เปลี่ยนที่ตัวเกจ -> แอปตาม
}

/* ---------- สถานะรวม ---------- */
const S = {
  link: "off",            // off | connecting | on
  live: null, liveT: 0,   // ค่าสดล่าสุดจากเกจ
  st: {},                 // สถานะ/ค่าตั้งของเกจ
  dtc: null, map: null,
  page: "home",
  hist: [],               // ประวัติ 60 วินาทีสำหรับกราฟ (ทุก 200 ms)
  gps: { kmh: null, t: 0, state: "off" },
  dirty: true
};
applyDay();
const nowMs = () => Date.now();
const live = () => (S.live && nowMs() - S.liveT < 2500 && (S.live.s === 2 || S.live.s === 3)) ? S.live : null;  // null = ยังไม่มีข้อมูลจาก ECU
const tpsPct = L => clamp((L.tps || 0) / 72.5 * 100, 0, 100);
const tpsShown = L => L.tps || 0;                                   // ค่าที่เกจแสดงเป็นตัวเลข TPS : ค่าดิบ ECU 0-72.5 (TPS_TILE_USE_PCT 1)
const tps100 = L => clamp((L.tps || 0) * 0.969, 0, 100);            // สเกล 100 ของเกจ (tps100 = ไบต์ x 5 x 0.0969) : ใช้เติมวงแหวน TPS ของหน้า R9
const gpsKmh = () => {                                   // ความเร็ว GPS : โมดูล NEO-6M ที่เกจ (ถ้ามี fix) > GPS มือถือ
  const L = S.live, src = S.st && S.st.spd;
  if (src !== 2 && L && L.gs != null && S.link === "on" && nowMs() - S.liveT < 2000) return L.gs;
  if (src === 3) return null;
  return (S.gps.kmh != null && nowMs() - S.gps.t < 3500) ? S.gps.kmh : null;
};
const trimPct = r => (r - 1) * 100;

/* ---------- ตัวช่วยตกแต่งตัวเลข ---------- */
const fx = (v, d) => isNum(v) ? v.toFixed(d) : "--";
const sgn = (v, d) => isNum(v) ? (v >= 0 ? "+" : "") + v.toFixed(d) : "--";
const pad2 = n => (n < 10 ? "0" : "") + n;
const fmtDur = s => pad2(Math.floor(s / 60)) + ":" + pad2(Math.floor(s % 60));
function afColor(a) {                                   // = colAfr ของเกจ (หน้า DATA) : <12 แดง , <13.5 ส้ม , <=15.5 เขียว , <=17 เหลือง , เกินนั้นส้ม
  if (!(a > 1)) return "#6b7c96";
  if (a < 12) return "#ff2a3a";
  if (a < 13.5) return "#ff9a1f";
  if (a <= 15.5) return "#2cf53a";
  if (a <= 17) return "#ffd400";
  return "#ff9a1f";
}
function afColorHome(a) {                               // = colAfrN ของเกจ (ช่อง AFR หน้า HOME) : <11 ฟ้า , <=16 เขียว , <=17.5 เหลือง , เกินนั้นส้ม
  if (!(a > 1)) return "#6b7c96";
  if (a < 11) return "#39cdfc";
  if (a <= 16) return "#2cf53a";
  if (a <= 17.5) return "#ffd400";
  return "#ff9a1f";
}
const EOT_CRIT = 125;                                   // เท่ากับ EOT_CRIT ใน config.h ของเกจ
function eotColor(c) {                                  // = colEot ของเกจ : <40 น้ำเงิน , <60 ฟ้า , <=110 เขียว , <=125 เหลือง , เกินนั้นแดง
  if (!isNum(c)) return "#6b7c96";
  if (c < 40) return "#2d8cff";
  if (c < 60) return "#39cdfc";
  if (c <= 110) return "#2cf53a";
  if (c <= EOT_CRIT) return "#ffd400";
  return "#ff2a3a";
}
function batColor(v) {                                  // = colBatt ของเกจ : <1 เทา , <11.8 แดง , <12.4 ส้ม , <=15 เขียว , เกินนั้นแดง
  if (!isNum(v) || v < 1) return "#6b7c96";
  if (v < 11.8) return "#ff2a3a";
  if (v < 12.4) return "#ff9a1f";
  if (v <= 15) return "#2cf53a";
  return "#ff2a3a";
}
/* สีช่องตาราง AF / INJ / IGT : ไล่สีเหมือน mapColor ในเกจ (ui.cpp) ทุกจุด
   AF : น้ำเงินม่วง (หนา AF ต่ำ) -> ฟ้า -> เขียว -> เหลือง -> ส้ม -> แดง (บาง AF สูง) */
const MAPG = {
  afr: [[10.0, [110, 50, 255]], [11.5, [30, 110, 255]], [12.4, [0, 184, 254]], [12.9, [0, 251, 254]], [13.1, [64, 251, 32]], [14.7, [253, 238, 3]], [16.0, [254, 144, 2]], [18.0, [252, 10, 32]]],
  inj: [[0, [254, 190, 2]], [3, [254, 144, 2]], [6, [253, 86, 9]], [12, [252, 10, 32]]],
  igt: [[0, [0, 184, 254]], [15, [64, 251, 32]], [30, [253, 238, 3]], [45, [252, 10, 32]]]
};
function mapGrad(st, v) {
  if (v <= st[0][0]) return "rgb(" + st[0][1].join(",") + ")";
  for (let i = 1; i < st.length; i++) if (v <= st[i][0]) {
    const A = st[i - 1], B = st[i], t = (v - A[0]) / (B[0] - A[0]);
    return "rgb(" + [0, 1, 2].map(k => Math.round(A[1][k] + (B[1][k] - A[1][k]) * t)).join(",") + ")";
  }
  return "rgb(" + st[st.length - 1][1].join(",") + ")";
}
const afCellColor = a => mapGrad(MAPG.afr, a), injCellColor = v => mapGrad(MAPG.inj, v), igtCellColor = v => mapGrad(MAPG.igt, v);
const afTpsTxt = c => Math.abs(c - Math.round(c)) < 0.05 ? String(Math.round(c)) : c.toFixed(1);   // หัวคอลัมน์ TPS เหมือนเกจ : 22 , 26 , 34.9 , 72.5

/* ---------- เลย์เอาต์ : ปรับความสูง 720 หน่วยให้พอดีจอ ---------- */
const appEl = $("#app");
let APPSCALE = 1;
function layout() {
  const iw = innerWidth, ih = innerHeight, portrait = ih > iw;
  const aw = portrait ? ih : iw, ah = portrait ? iw : ih;
  let s = ah / 720, w = aw / s;
  if (w < 1000) { w = 1000; s = aw / 1000; }
  APPSCALE = s;
  document.documentElement.style.setProperty("--s", s);
  appEl.style.width = w + "px";
  appEl.style.height = (ah / s) + "px";
  appEl.style.transform = portrait ? "translate(" + iw + "px,0) rotate(90deg) scale(" + s + ")" : "scale(" + s + ")";
  S.dirty = true;
  if (window.onRelayout) window.onRelayout();
}
addEventListener("resize", layout);
addEventListener("orientationchange", () => setTimeout(layout, 150));

/* ---------- ข้อความ/กล่องยืนยัน ---------- */
let toastT = null;
function toast(msg, ms) {
  const t = $("#toast"); t.textContent = msg; t.classList.add("show");
  clearTimeout(toastT); toastT = setTimeout(() => t.)NATHTML"
R"NATHTML(classList.remove("show"), ms || 2200);
}
function confirmBox(msg, yesLabel) {
  return new Promise(res => {
    const m = $("#modal"); $("#mdMsg").textContent = msg; $("#mdYes").textContent = yesLabel || T("ยืนยัน");
    m.classList.add("show");
    const done = v => { m.classList.remove("show"); $("#mdYes").onclick = $("#mdNo").onclick = null; res(v); };
    $("#mdYes").onclick = () => done(true); $("#mdNo").onclick = () => done(false);
  });
}

/* ============================================================
   การเชื่อมต่อเกจ (WebSocket)  ws://<ip>:81/
   ============================================================ */
let ws = null, retryT = null;
function host() {
  if (cfg.ip) return cfg.ip;
  const l = location.hostname;
  if (/^\d+\.\d+\.\d+\.\d+$/.test(l) && l !== "127.0.0.1") return l;      // เปิดหน้านี้จาก http://192.168.4.1 ของเกจโดยตรง
  return "192.168.4.1";
}
function send(s) { if (ws && ws.readyState === 1) { ws.send(s); return true; } return false; }
function setLink(v) { if (S.link !== v) { S.link = v; if (v !== "on" && typeof DAYSYNC !== "undefined") DAYSYNC.seen = null; S.dirty = true; updateBanner(); } }
function connect() {
  clearTimeout(retryT);
  if (ws) { try { ws.onclose = ws.onerror = ws.onmessage = ws.onopen = null; ws.close(); } catch (e) {} ws = null; }
  setLink("connecting");
  try { ws = new WebSocket("ws://" + host() + ":81/"); } catch (e) { retryT = setTimeout(connect, 1800); return; }
  ws.onmessage = e => { if (typeof e.data === "string") onMsg(e.data); };
  ws.onopen = () => { /* รอ hello */ };
  ws.onclose = ws.onerror = () => {
    if (ws) { ws.onclose = ws.onerror = null; }
    setLink("off"); S.live = null; retryT = setTimeout(connect, 1500);
  };
}
function onMsg(txt) {
  let o; try { o = JSON.parse(txt); } catch (e) { return; }
  switch (o.t) {
    case "hello": setLink("on"); gpsKick(); send("Q s"); send("Q t"); break;
    case "d": S.live = o; S.liveT = nowMs(); onLive(o); break;
    case "s": S.st = o; if (o.lang !== undefined) i18nFromGauge(+o.lang); if (o.ssid && cfg.wifiName !== o.ssid) { cfg.wifiName = o.ssid; saveCfg(); } S.dirty = true; daySyncFromGauge(o); if (window.onStatus) window.onStatus(); break;
    case "dtc": S.dtc = o; S.dirty = true; if (window.onDtc) window.onDtc(o); break;
    case "th": if (typeof thLoad === "function") thLoad(o); break;
    case "map": S.map = o; S.mapT = nowMs(); S.dirty = true; if (window.onMap) window.onMap(); break;
  }
}
/* สั่งตั้งค่าที่เกจ (เกจจำค่าไว้เอง) ; ปรับค่าในแอปทันทีให้หน้าจอไม่ค้าง */
function gset(key, val) {
  if (S.st) S.st[key] = val;
  send("P " + key + " " + Math.round(val));
  S.dirty = true;
}
function updateBanner() {
  const b = $("#banner");
  if (S.link === "on") { b.classList.remove("show"); return; }
  const wn = cfg.wifiName || "NAT-GAUGE";
  $("#banMsg").textContent = S.link === "connecting" ? T("กำลังเชื่อมต่อเกจ… ต่อ Wi-Fi ชื่อ ") + wn + T(" ก่อน") : T("ไม่ได้เชื่อมต่อเกจ — ตรวจว่าต่อ Wi-Fi ") + wn + T(" แล้ว (ถ้ามีถามว่า 'ไม่มีอินเทอร์เน็ต' ให้เลือกคงการเชื่อมต่อไว้)");
  b.classList.add("show");
}
$("#banBtn").onclick = () => connect();

/* ============================================================
   GPS มือถือ -> ความเร็ว (แอปใช้ GPS นี้ ; ส่งให้เกจแสดงด้วย)
   ============================================================ */
let gpsWatch = null, gpsPrev = null;
function gpsKmhOf(c, t) {
  if (c.speed != null && !isNaN(c.speed) && c.speed >= 0) return c.speed * 3.6;
  if (gpsPrev && t > gpsPrev.t) {
    const R = 6371000, dLa = (c.latitude - gpsPrev.la) * Math.PI / 180, dLo = (c.longitude - gpsPrev.lo) * Math.PI / 180, la = c.latitude * Math.PI / 180;
    const a = Math.sin(dLa / 2) ** 2 + Math.cos(la) * Math.cos(gpsPrev.la * Math.PI / 180) * Math.sin(dLo / 2) ** 2;
    return 2 * R * Math.asin(Math.sqrt(a)) / ((t - gpsPrev.t) / 1000) * 3.6;
  }
  return null;
}
function onGpsFix(c, ts) {
  let k = gpsKmhOf(c, ts); gpsPrev = { la: c.latitude, lo: c.longitude, t: ts };
  if (k == null || (c.accuracy && c.accuracy > 80)) return;
  if (k < 1.5) k = 0;                                  // นิ่ง: กัน GPS สั่น
  S.gps.kmh = k; S.gps.t = nowMs(); S.gps.state = "ok"; S.gps.acc = c.accuracy || null; S.dirty = true;
}
function gpsStop() {
  if (gpsWatch != null) {
    const C = window.Capacitor && window.Capacitor.Plugins && window.Capacitor.Plugins.Geolocation;
    try { if (C && typeof gpsWatch === "string") C.clearWatch({ id: gpsWatch }); else navigator.geolocation.clearWatch(gpsWatch); } catch (e) {}
  }
  gpsWatch = null; gpsPrev = null; S.gps.kmh = null; S.gps.state = "off"; send("S -1");
}
function gpsKick() {
  if (!cfg.gps) { gpsStop(); return; }
  if (gpsWatch != null || STILL) return;
  const C = window.Capacitor && window.Capacitor.Plugins && window.Capacitor.Plugins.Geolocation;
  if (C && C.watchPosition) {
    gpsWatch = "pending"; S.gps.state = "wait";
    C.requestPermissions().catch(() => {}).then(() => C.watchPosition({ enableHighAccuracy: true, timeout: 15000, maximumAge: 0 }, (p, err) => {
      if (err || !p) { S.gps.state = "wait"; return; }
      onGpsFix(p.coords, p.timestamp || Date.now());
    })).then(id => { gpsWatch = id; }, () => { S.gps.state = "denied"; gpsWatch = null; });
    return;
  }
  if (!navigator.geolocation || !window.isSecureContext) { S.gps.state = "nosupport"; return; }
  S.gps.state = "wait";
  gpsWatch = navigator.geolocation.watchPosition(p => onGpsFix(p.coords, p.timestamp), e => { S.gps.state = e.code === 1 ? "denied" : "wait"; },
    { enableHighAccuracy: true, maximumAge: 0, timeout: 15000 });
}
setInterval(() => {                                    // ส่งความเร็ว GPS ให้เกจ (ให้ช่อง SPEED ของเกจยังทำงานเหมือนเดิม)
  if (S.link !== "on") return;
  const k = gpsKmh();
  send(k != null ? "S " + k.toFixed(1) : "S -1");
}, 1000);

/* ============================================================
   สถิติความเร็ว (MAX / ระยะทริป / เฉลี่ย / เวลา / กราฟ 60 วินาที) : นับจากความเร็ว GPS ที่ใช้อยู่ (gpsKmh) ไม่ต้องมี ECU
   จำค่าไว้ในมือถือ ; ปุ่ม T("รีเซ็ต MAX / ระยะทริป") ในหน้า GPS ล้างทั้งหมด และสั่งเกจล้าง MAX ของหน้า R3 ด้วย (C x)
   ============================================================ */
const GPSX = { max: 0, dist: 0, time: 0, hist: [], t: 0, hT: 0, sT: 0, avg: null };
try { const o = JSON.parse(LS.get("nat.gpsx") || "{}"); GPSX.max = +o.max || 0; GPSX.dist = +o.dist || 0; GPSX.time = +o.time || 0; } catch (e) {}
if (STILL) { GPSX.max = 168; GPSX.dist = 12.4; GPSX.time = 582; GPSX.avg = 74; GPSX.hist = [10, 18, 24, 30, 36, 40, 46, 50, 54, 52, 56, 60, 58, 62, 66, 64, 68, 66, 62, 66, 70, 74, 79, 84, 80, 86, 90, 92, 94, 96, 100, 104, 108, 102, 99, 104, 110, 112, 108, 112, 113, 112, 111, 112, 110, 112, 113, 112, 111, 112, 112, 112, 112, 111, 112, 112, 112, 112, 112, 112]; }
function gpsxSave() { LS.set("nat.gpsx", JSON.stringify({ max: +GPSX.max.toFixed(1), dist: +GPSX.dist.toFixed(3), time: Math.round(GPSX.time) })); }
function gpsxReset(fromBtn) {
  GPSX.max = 0; GPSX.dist = 0; GPSX.time = 0; GPSX.hist = []; GPSX.avg = null; gpsxSave(); S.dirty = true;
  if (fromBtn && S.link === "on") send("C x");
}
setInterval(() => {
  if (STILL) return;
  const now = nowMs(), dt = GPSX.t ? Math.min((now - GPSX.t) / 1000, 1) : 0; GPSX.t = now;
  const k = gpsKmh();
  if (k == null) return;
  if (k > GPSX.max) GPSX.max = k;
  GPSX.dist += k * dt / 3600; GPSX.time += dt;
  if (now - GPSX.hT >= 1000) { GPSX.hT = now; GPSX.hist.push(k); if (GPSX.hist.length > 60) GPSX.hist.shift(); }
  if (now - GPSX.sT >= 5000) { GPSX.sT = now; gpsxSave(); }
  S.dirty = true;
}, 250);

/* ---------- ค้างหน้าจอ ---------- */
let wl = null;
function wakeKick() {
  if (!cfg.wake) { if (wl) { try { wl.release(); } catch (e) {} wl = null; } return; }
  try { if (navigator.wakeLock && !wl) navigator.wakeLock.request("screen").then(l => { wl = l; l.addEventListener("release", () => { wl = null; }); }).catch(() => {}); } catch (e) {}
}
document.addEventListener("visibilitychange", () => { if (!document.hidden) { wakeKick();)NATHTML"
R"NATHTML( if (S.link !== "on") connect(); } });

/* ============================================================
   ประวัติสำหรับกราฟ + บันทึกการไล่รถ (REC)
   ============================================================ */
let histT = 0;
function pushHist(L, now) {
  if (now - histT < 200) return; histT = now;
  S.hist.push({ t: now, rpm: L.rpm, tps: tpsPct(L), af: L.af, eot: L.eot, o2: L.o2, lt: trimPct(L.lt), st: trimPct(L.st), bat: L.bat });
  if (S.hist.length > 300) S.hist.shift();
}
const COLS = ["t", "rpm", "tps", "af", "eot", "spd", "bat", "lt", "st", "map", "spk", "inj", "bn"];   // ลำดับคอลัมน์ในแถวข้อมูลที่บันทึก
const Rec = { on: false, t0: 0, rows: [], last: 0, idle: 0, id: 0 };
function sessions() { try { return JSON.parse(LS.get("nat.sess") || "[]"); } catch (e) { return []; } }
function calcStats(rows) {
  const st = { n: rows.length, dur: rows.length ? rows[rows.length - 1][0] : 0, maxSpd: 0, maxRpm: 0, maxT: 0, avgAf: 0 };
  let afs = 0, afn = 0;
  rows.forEach(r => { if (r[5] > st.maxSpd) st.maxSpd = r[5]; if (r[1] > st.maxRpm) st.maxRpm = r[1]; if (r[4] > st.maxT) st.maxT = r[4]; if (r[3] > 5) { afs += r[3]; afn++; } });
  st.avgAf = afn ? afs / afn : 0;
  return st;
}
function recStart() {
  if (Rec.on) return;
  Rec.on = true; Rec.t0 = nowMs(); Rec.rows = []; Rec.last = 0; Rec.idle = 0;
  toast(T("เริ่มบันทึก (REC)")); S.dirty = true;
}
function recStop(auto) {
  if (!Rec.on) return;
  Rec.on = false;
  if (Rec.rows.length >= 5) {
    const list = sessions(), stt = calcStats(Rec.rows);
    const item = { id: Rec.t0, t0: Rec.t0, st: stt, rows: Rec.rows.map(r => r.map(v => typeof v === "number" ? +v.toFixed(2) : v)) };
    list.unshift(item);
    while (list.length > 8) list.pop();
    while (list.length && !LS.set("nat.sess", JSON.stringify(list))) list.pop();       // เต็มโควตา -> ทิ้งอันเก่า
    toast(auto ? T("หยุดบันทึกอัตโนมัติ — เก็บการไล่รถแล้ว") : T("หยุดบันทึก — เก็บการไล่รถแล้ว"));
  } else toast(T("หยุดบันทึก (ข้อมูลสั้นเกินไป ไม่เก็บ)"));
  S.dirty = true; if (window.onSessions) window.onSessions();
}
function recSample(L, now) {
  if (!Rec.on) return;
  if (now - Rec.last < 1000 / cfg.logHz) return;
  Rec.last = now;
  const g = gpsKmh();
  Rec.rows.push([(now - Rec.t0) / 1000, L.rpm, tpsPct(L), L.af, L.eot, g != null ? g : (isNum(L.spd) ? L.spd : 0), L.bat, trimPct(L.lt), trimPct(L.st), isNum(L.map) ? L.map : 0, L.spk, L.inj, L.bn ? 1 : 0]);
  if ((now - Rec.t0) / 1000 > cfg.logMax * 60) recStop(true);
}
function autoRecTick(L, now) {
  if (!cfg.autoRec) return;
  if (!Rec.on && L.rpm > 800) recStart();
  else if (Rec.on) { if (L.rpm < 300) { if (!Rec.idle) Rec.idle = now; else if (now - Rec.idle > 10000) recStop(true); } else Rec.idle = 0; }
}
function exportCsv(rows, name) {
  const csv = COLS.join(",") + "\n" + rows.map(r => r.map(v => typeof v === "number" ? +v.toFixed(3) : v).join(",")).join("\n");
  const file = name || "nat-drive.csv";
  try {
    const f = new File([csv], file, { type: "text/csv" });
    if (navigator.canShare && navigator.canShare({ files: [f] })) { navigator.share({ files: [f], title: file }).catch(() => {}); return; }
  } catch (e) {}
  try {
    const a = document.createElement("a"); a.href = URL.createObjectURL(new Blob([csv], { type: "text/csv" })); a.download = file;
    document.body.appendChild(a); a.click(); setTimeout(() => { URL.revokeObjectURL(a.href); a.remove(); }, 500); toast(T("ดาวน์โหลด ") + file); return;
  } catch (e) {}
  try { navigator.clipboard.writeText(csv); toast(T("คัดลอก CSV ไว้ในคลิปบอร์ดแล้ว")); } catch (e) { toast(T("ส่งออกไม่ได้บนเครื่องนี้")); }
}

/* ============================================================
   แจ้งเตือน (แบนเนอร์ + สั่น + เสียงบี๊บ)
   ============================================================ */
let actx = null;
function beep(f, ms) {
  if (!cfg.beep) return;
  try {
    actx = actx || new (window.AudioContext || window.webkitAudioContext)();
    const o = actx.createOscillator(), g = actx.createGain(); o.type = "square"; o.frequency.value = f;
    g.gain.value = 0.12; o.connect(g); g.connect(actx.destination); o.start(); o.stop(actx.currentTime + ms / 1000);
  } catch (e) {}
}
document.addEventListener("pointerdown", () => { try { actx = actx || new (window.AudioContext || window.webkitAudioContext)(); if (actx.state === "suspended") actx.resume(); } catch (e) {} }, { once: true });
const AL = { act: {}, since: {}, last: {} };
function alertCheck(L, now) {
  const st = S.st || {};
  const tpc = tpsPct(L);
  const cond = {
    temp: !!L.ta || (st.tOn === 1 && L.eot >= (st.tC || 110)),
    shift: !!L.sa,
    bounce: !!L.bn && L.rpm >= 500,
    lean: cfg.afLeanOn && tpc >= 60 && L.rpm > 3000 && L.af > cfg.afLean,
    rich: cfg.afRichOn && L.rpm > 1200 && L.af > 5 && L.af < cfg.afRich,
    batt: cfg.battOn && L.rpm > 1500 && L.bat > 1 && L.bat < cfg.battLow
  };
  const txt = {
    temp: [T("เครื่องร้อน! ") + Math.round(L.eot) + "°C", ""], shift: [T("เปลี่ยนเกียร์!"), "y"], bounce: [T("ล็อกโหมดด่วน (โหมดเด้ง)"), "p"],
    lean: [T("ผสมบาง AF ") + fx(L.af, 1), "y"], rich: [T("น้ำมันหนา AF ") + fx(L.af, 1), "y"], batt: [T("แบตเตอรี่ต่ำ ") + fx(L.bat, 1) + " V", ""]
  };
  const bar = $("#alertbar"); let html = "";
  for (const k in cond) {
    if (cond[k]) { if (!AL.since[k]) AL.since[k] = now; } else AL.since[k] = 0;
    const need = (k === "lean" || k === "rich" || k === "batt") ? 1500 : 0;       // ต้องเข้าเงื่อนไขต่อเนื่องก่อน (กันเตือนผิดตอนปล่อยคันเร่ง)
    const on = cond[k] && now - AL.since[k] >= need;
    if (on) {
      html += '<div class="alertchip ' + txt[k][1] + '">' + txt[k][0] + "</div>";
      if (!AL.act[k] || now - (AL.last[k] || 0) > 6000) {
        AL.last[k] = now;
        if (cfg.vib && navigator.vibrate) { try { navigator.vibrate([220, 90, 220]); } catch (e) {} }
        beep(k === "shift" ? 1500 : 900, 160);
      }
    }
    AL.act[k] = on;
  }
  if (bar.innerHTML !== html) { bar.innerHTML = html; bar.style.display = html ? "flex" : "none"; }
  L._alert = AL.act;
}

/* ---------- เมื่อได้ค่าสดจากเกจ ---------- */
function onLive(L) {
  const now = nowMs();
  if (L.s === 2 || L.s === 3) { if (typeof pkTick === "function") pkTick(L); pushHist(L, now); recSample(L, now); autoRecTick(L, now); alertCheck(L, now); }
  S.dirty = true;
}

/* ============================================================
   หน้าจอ : เครื่องมือกราฟ, Home, AF Map, DTC, Sensors
   ============================================================ */
const cache = {};
function put(id, txt, color) {                         // อัปเดตข้อความเฉพาะเมื่อเปลี่ยน
  const e = cache[id] || (cache[id] = { el: document.getElementById(id), t: null, c: null });
  if (!e.el) return;
  if (e.t !== txt) { e.el.textContent = txt; e.t = txt; }
  if (color !== undefined && e.c !== color) { e.el.style.color = dc(color); e.c = color; }
}

/* ---------- กราฟเส้นบน canvas ---------- */
function prepCanvas(cv) {
  const w = cv.clientWidth, h = cv.clientHeight;
  if (!w || !h) return null;
  const k = Math.max(1, (window.devicePixelRatio || 1) * APPSCALE), bw = Math.round(w * k), bh = Math.round(h * k);
  if (cv.width !== bw || cv.height !== bh) { cv.width = bw; cv.height = bh; }
  const c = cv.getContext("2d"); c.setTransform(k, 0, 0, k, 0, 0); c.clearRect(0, 0, w, h);
  return { c, w, h };
}
/* o: {xmin,xmax,xticks:[{v,l}],axes:[{min,max,ticks:[{v,l}],color}],series:[{pts,color,ax,w}],marker:{x,color},pad:{l,r,t,b}} */
function drawChart(cv, o) {
  const P = prepCanvas(cv); if (!P) return;
  const { c, w, h } = P, ax = o.axes || [];
  const pl = (o.pad && o.pad.l) || (ax[0] ? 66 : 20), pr = (o.pad && o.pad.r) || (ax[1] ? 66 : 20), pt = (o.pad && o.pad.t) || 44, pb = 44;
  const X = v => pl + (v - o.xmin) / (o.xmax - o.xmin) * (w - pl - pr);
  const Y = (v, a) => { const A = ax[a || 0]; return h - pb - (v - A.min) / (A.max - A.min) * (h - pt - pb); };
  const DY = cfg.day; c.strokeStyle = DY ? "#0b162626" : "#ffffff1c"; c.lineWidth = 1; c.fillStyle = dc("#cfd8ea"); c.font = "600 2)NATHTML"
R"NATHTML(0px system-ui,sans-serif";
  (o.xticks || []).forEach(t => { const x = X(t.v); c.beginPath(); c.moveTo(x, pt); c.lineTo(x, h - pb); c.stroke(); c.textAlign = "center"; c.fillText(t.l, x, h - 14); });
  ax.forEach((A, i) => (A.ticks || []).forEach(t => {
    const y = Y(t.v, i); if (i === 0) { c.beginPath(); c.moveTo(pl, y); c.lineTo(w - pr, y); c.stroke(); }
    c.fillStyle = dc(A.color || "#fff"); c.font = "700 21px system-ui,sans-serif"; c.textAlign = i === 0 ? "right" : "left"; c.fillText(t.l, i === 0 ? pl - 8 : w - pr + 8, y + 7);
  }));
  c.strokeStyle = DY ? "#3a4b68" : "#e6ecf8"; c.lineWidth = 1.6; c.strokeRect(pl, pt, w - pl - pr, h - pt - pb);
  c.save(); c.beginPath(); c.rect(pl, pt, w - pl - pr, h - pt - pb); c.clip();
  (o.series || []).forEach(s => {
    if (!s.pts || s.pts.length < 2) return;
    c.strokeStyle = dc(s.color); c.lineWidth = s.w || 3.2; c.lineJoin = "round"; c.globalAlpha = s.alpha || 1; c.beginPath();
    let st = false; s.pts.forEach(p => { if (p[1] == null) { st = false; return; } const x = X(p[0]), y = Y(p[1], s.ax); if (!st) { c.moveTo(x, y); st = true; } else c.lineTo(x, y); });
    c.stroke(); c.globalAlpha = 1;
    if (s.dots) s.pts.forEach(p => { if (p[1] == null) return; c.fillStyle = dc(s.color); c.beginPath(); c.arc(X(p[0]), Y(p[1], s.ax), 4.5, 0, 7); c.fill(); });
  });
  if (o.marker) { const x = X(o.marker.x); c.strokeStyle = dc(o.marker.color || "#fff"); c.setLineDash([6, 6]); c.lineWidth = 2; c.beginPath(); c.moveTo(x, pt); c.lineTo(x, h - pb); c.stroke(); c.setLineDash([]); }
  c.restore();
  if (o.legend) {
    c.font = "700 22px system-ui,sans-serif"; let tw = o.legend.reduce((a, l) => a + c.measureText(l[0]).width + 62, 0), x = (w - tw) / 2;
    c.fillStyle = DY ? "#ffffff" : "#070b12"; c.strokeStyle = DY ? "#3a4b68" : "#e6ecf8"; c.lineWidth = 1.4; c.beginPath(); c.roundRect ? c.roundRect(x - 14, 4, tw + 18, 34, 8) : c.rect(x - 14, 4, tw + 18, 34); c.fill(); c.stroke();
    o.legend.forEach(l => { c.fillStyle = dc(l[1]); c.fillRect(x, 17, 26, 8); c.fillStyle = dc("#fff"); c.textAlign = "left"; c.fillText(l[0], x + 34, 29); x += c.measureText(l[0]).width + 62; });
  }
}
const tk = (a, b, st, f) => { const r = []; for (let v = a; v <= b + 1e-9; v += st) r.push({ v, l: f ? f(v) : String(v) }); return r; };

/* ============================================================
   HOME
   ============================================================ */
const DIAL = { cx: 200, cy: 190, a0: 150, sweep: 225 };
function dialAng(rpm) { return DIAL.a0 + DIAL.sweep * clamp(rpm, 0, cfg.rpmMax) / cfg.rpmMax; }
function polar(r, deg) { const a = deg * Math.PI / 180; return [DIAL.cx + r * Math.cos(a), DIAL.cy + r * Math.sin(a)]; }
function arcPath(r, d0, d1) { const p0 = polar(r, d0), p1 = polar(r, d1); return "M" + p0[0].toFixed(1) + " " + p0[1].toFixed(1) + "A" + r + " " + r + " 0 " + (d1 - d0 > 180 ? 1 : 0) + " 1 " + p1[0].toFixed(1) + " " + p1[1].toFixed(1); }
function buildDial() {
  const svg = $("#dialSvg"), mid = clamp(cfg.redStart, 1000, cfg.rpmMax), am = dialAng(mid), ae = DIAL.a0 + DIAL.sweep;
  let s = '<defs><linearGradient id="gB" x1="0" y1="1" x2="1" y2="0"><stop offset="0" stop-color="#0a54e8"/><stop offset=".6" stop-color="#2da9ff"/><stop offset="1" stop-color="#9bd3ff"/></linearGradient>' +
    '<linearGradient id="gR" x1="0" y1="0" x2="1" y2="1"><stop offset="0" stop-color="#ff5a5a"/><stop offset=".5" stop-color="#ff0314"/><stop offset="1" stop-color="#c40010"/></linearGradient>' +
    '<filter id="glow" x="-30%" y="-30%" width="160%" height="160%"><feGaussianBlur stdDeviation="3.2" result="b"/><feMerge><feMergeNode in="b"/><feMergeNode in="SourceGraphic"/></feMerge></filter></defs>';
  s += '<path d="' + arcPath(150, DIAL.a0 - 2, ae + 2) + '" stroke="#06101f" stroke-width="34" fill="none" stroke-linecap="round"/>';
  s += '<path d="' + arcPath(150, DIAL.a0, am) + '" stroke="url(#gB)" stroke-width="26" fill="none" filter="url(#glow)"/>';
  s += '<path d="' + arcPath(142, DIAL.a0 + 1, am) + '" stroke="#d8efff" stroke-opacity=".75" stroke-width="3" fill="none"/>';
  s += '<path d="' + arcPath(150, am, ae) + '" stroke="url(#gR)" stroke-width="26" fill="none" filter="url(#glow)"/>';
  s += '<path d="' + arcPath(142, am, ae) + '" stroke="#ffb0b0" stroke-opacity=".7" stroke-width="3" fill="none"/>';
  for (let r = 0; r <= cfg.rpmMax; r += 500) {
    const maj = r % 1000 === 0, a = dialAng(r), p0 = polar(maj ? 116 : 124, a), p1 = polar(136, a);
    s += '<line x1="' + p0[0].toFixed(1) + '" y1="' + p0[1].toFixed(1) + '" x2="' + p1[0].toFixed(1) + '" y2="' + p1[1].toFixed(1) + '" stroke="#fff" stroke-width="' + (maj ? 3.4 : 1.6) + '" stroke-linecap="round"/>';
    if (r % 2000 === 0) { const q = polar(96, a); s += '<text x="' + q[0].toFixed(1) + '" y="' + (q[1] + 8).toFixed(1) + '" text-anchor="middle" font-size="25" font-weight="800" font-style="italic" fill="#fff">' + (r / 1000) + "</text>"; }
  }
  s += '<g id="dMark" style="transition:transform .06s linear"><line x1="' + (DIAL.cx + 104) + '" y1="' + DIAL.cy + '" x2="' + (DIAL.cx + 170) + '" y2="' + DIAL.cy + '" stroke="#fff" stroke-width="5" stroke-linecap="round" filter="url(#glow)"/></g>';
  svg.innerHTML = s;
}
function renderHome() {
  const L = live(), ok = !!L;
  const rpm = ok ? L.rpm : 0;
  put("hRpm", ok ? zRpmTxt(rpm) : "0", ok ? rRpmCol(rpm) || "#fff" : "#fff");   // เหมือนเกจ : ปัดเป็น 10 , มีจุลภาค , ส้ม >= 8,000 , แดง >= 8,500
  $("#dMark").setAttribute("transform", "rotate(" + dialAng(rpm).toFixed(1) + " " + DIAL.cx + " " + DIAL.cy + ")");
  const tp = ok ? tpsPct(L) : 0;
  $("#hWot").classList.toggle("on", ok && tp >= 75);
  const g = gpsKmh(); put("hSpd", g != null ? String(Math.round(g)) : "--");
  put("hMax", GPSX.max >= 0.5 ? String(Math.round(GPSX.max)) : "--");
  put("hAf", ok && L.af > 1 ? fx(L.af, 1) : "--", ok ? afColorHome(L.af) : "#6b7c96");
  put("hTps", ok ? String(Math.round(tpsShown(L))) : "--");
  put("hMap", ok && isNum(L.map) ? fx(L.map, 1) : "--");
  const hot = ok && (L.ta || L.eot >= EOT_CRIT || (S.st.tOn === 1 && L.eot >= (S.st.tC || 110)));   // เกจ : sEot >= EOT_CRIT หรือเตือนอุณหภูมิ
  put("hEot", ok ? String(Math.round(L.eot)) : "--", hot ? "#ff2a3a" : "#fff");
  const ect = ok ? (isNum(L.ect) ? L.ect : L.eot) : null;
  put("hEct", ok ? String(Math.round(ect)) : "--", hot ? "#ff2a3a" : "#fff");
  $("#tHeat").classList.toggle("flash", !!hot);
  const bn = ok && L.bn;
  put("hLt", ok ? (L.lt < 0 ? "-" : "+") + Math.abs(L.lt).toFixed(3) : "--", bn ? "#ff9a1f" : "#36f902");
  put("hSt", ok ? (L.st < 0 ? "-" : "+") + Math.abs(L.st).toFixed(3) : "--", bn ? "#ff9a1f" : "#39cdfc");
  put("hSpk", ok ? fx(L.spk, 1) : "--", bn ? "#ff2a3a" : "#fff");
  put("hInj", ok ? fx(L.inj, 2) : "--");      // เกจแสดง ms ทศนิยม 2 ตำแหน่ง (เดิมแอปแสดง µs)
  put("hMode", ok ? (String(L.md)) : "--", bn ? "#ff2a3a" : "#d608f7");
  $("#tMode").classList.toggle("flash", !!bn);
  // ไอคอนสถานะ
  const eo = S.link === "on" ? (ok ? { t: "ECU : Connected", c: "#2cf53a" } : { t: S.live && S.live.s === 1 ? "ECU : Connecting" : "ECU : Offline", c: "#ffd400" }) : { t: "Gauge : Offline", c: "#ff3b3b" };
  put("ecuTxt", eo.t, eo.c); $("#ecuDot").style.background = eo.c; $("#ecuDot").style.boxShadow = "0 0 10px " + eo.c;
  $("#icLink").classList.toggle("off", S.link !== "on");
  $("#icGps").classList.toggle("off", !(S.gps.state === "ok"));
}

/* ============================================================
   AF MAP
   ============================================================ */
const AFS = { tab: "table", kind: "afr", row: 6, col: 19, yaw: 0.6, auto: true };
const KIND = { afr: { n: "AF", d: 1, col: afCellColor, lo: 10, hi: 18 }, inj: { n: "INJ (ms)", d: 2, col: injCellColor, lo: 0, hi: 10 }, igt: { n: "IGT (°)", d: 1, col: igtCellColor, lo: 0, hi: 40 } };
const AF_ROWS = (() => { const a = []; for (let r = 1000; r <= 12000; r += 500) a.push(r); return a; })(), AF_COLS = [0, 0.5, 1, 1.5, 2, 2.5, 3, 4, 5, 6, 7, 8, 10, 12.5, 15, 17.5, 20, 22.4, 25, 27.5, 30)NATHTML"
R"NATHTML(, 34.9, 39.8, 45, 50, 54.9, 59.9, 66, 72.5];   // ค่าเริ่มต้น ; ตารางจริงมาจากเกจ (map.cpp)
function afDims() { const M = S.map; return [(M ? M.rows : AF_ROWS).length, (M ? M.cols : AF_COLS).length]; }
function buildAfTable() {
  const T = $("#afTable"), rows = (S.map && S.map.rows) || AF_ROWS, cols = (S.map && S.map.cols) || AF_COLS, NC = cols.length;
  T.style.gridTemplateColumns = "96px repeat(" + NC + ",minmax(84px,1fr))"; T.style.gridAutoRows = "46px";
  let h = '<div class="afh corner"><span class="a">TPS</span><span class="b">RPM</span></div>';
  cols.forEach(c => h += '<div class="afh ch">' + afTpsTxt(c) + "</div>");
  rows.forEach((r, i) => { h += '<div class="afh rr">' + r + "</div>"; for (let j = 0; j < NC; j++) h += '<div class="afc empty" id="ac' + i + "_" + j + '">–</div>'; });
  T.innerHTML = h; AFS.cells = null;
}
function liveCell() {
  const L = live(); if (!L || !S.map) return null;
  const rows = S.map.rows, cols = S.map.cols, tp = L.tps;
  if (L.rpm < 1150 || L.rpm >= 12050) return null;                          // เหมือน mapRowOfRpm ของเกจ : ช่วง 1200-12000 ทุก 100 แล้วรวมเป็นแถวละ 500
  const r100 = Math.min(108, Math.max(0, Math.round((L.rpm - 1200) / 100))), bi = Math.max(0, Math.min(rows.length - 1, Math.floor((1200 + r100 * 100) / 500) - Math.floor(1200 / 500)));
  let bj = 0, bd = 1e9; cols.forEach((c, j) => { const d = Math.abs(c - tp); if (d < bd) { bd = d; bj = j; } });
  return [bi, bj];
}
function renderAfHead() {
  const L = live(); put("afRpm", L ? String(Math.round(L.rpm)) : "0"); put("afTps", L ? fx(L.tps, 1) : "--");
}
function renderAfTable() {
  const M = S.map, K = KIND[AFS.kind]; if (!M || !M[AFS.kind]) return;
  const [NR, NC] = afDims();
  if (!AFS.cells) { AFS.cells = []; for (let i = 0; i < NR; i++) { AFS.cells[i] = []; for (let j = 0; j < NC; j++) AFS.cells[i][j] = document.getElementById("ac" + i + "_" + j); } }
  const cur = liveCell();
  for (let i = 0; i < NR; i++) for (let j = 0; j < NC; j++) {
    const e = AFS.cells[i][j]; if (!e) continue; const v = M[AFS.kind][i * NC + j], n = M.n[i * NC + j], key = n ? v + "|" + AFS.kind : "x";
    if (e._k !== key) {
      e._k = key;
      if (n) { e.className = "afc"; e.textContent = v.toFixed(K.d); const cc = K.col(v), m = cc.match(/\d+/g); e.style.setProperty("--cc", cc); e.style.color = (m[0] * 30 + m[1] * 59 + m[2] * 11) / 100 > 105 ? "#000" : "#fff"; } else { e.className = "afc empty"; e.textContent = "–"; e.style.removeProperty("--cc"); e.style.color = ""; }   // ตัวอักษรเข้ม/ขาวตามความสว่างพื้น เหมือน mapTxtOn ของเกจ
    }
    const isCur = !!cur && cur[0] === i && cur[1] === j;
    if (e._c !== isCur) { e._c = isCur; e.classList.toggle("cur", isCur); }
  }
}
function afData(i, j) { const M = S.map; const NC = M ? M.cols.length : 0; return M && M.n[i * NC + j] ? M[AFS.kind][i * NC + j] : null; }
function renderAfChart() {
  const M = S.map, cv = $("#afCv"); if (!M) return;
  const K = KIND[AFS.kind], L = live();
  const ay = AFS.kind === "afr" ? { min: 10, max: 18, ticks: tk(10, 18, 2, v => v.toFixed(0)), color: "#cfd8ea" } : { min: K.lo, max: K.hi, ticks: tk(K.lo, K.hi, (K.hi - K.lo) / 5, v => v.toFixed(0)), color: "#cfd8ea" };
  const [NR, NC] = afDims(); const pal = ["#39cdfc", "#2cf53a", "#ffe500", "#ff9a1f", "#ff2a3a", "#d608f7", "#1f86ff", "#7dffb0", "#ffd0a0", "#ff6ab0", "#a0a0ff"];
  if (AFS.tab === "3d") { draw3d(cv); return; }
  const o = { axes: [ay], series: [], pad: { l: 70, r: 24, t: 60 } };
  if (AFS.tab === "tps") {
    o.xmin = 0; o.xmax = 72.5; o.xticks = [0, 10, 20, 30, 40, 50, 60, 72.5].map(v => ({ v, l: String(v) }));
    for (let i = 0; i < NR; i++) { const pts = M.cols.map((c, j) => [c, afData(i, j)]); o.series.push({ pts, color: pal[i % 11], ax: 0, w: i === AFS.row ? 5 : 2, alpha: i === AFS.row ? 1 : .35, dots: i === AFS.row }); }
    if (L) o.marker = { x: clamp(L.tps, 0, 72.5), color: "#fff" };
  } else {
    o.xmin = M.rows[0]; o.xmax = M.rows[NR - 1]; o.xticks = M.rows.filter((r, i) => i % 2 === 0).map(r => ({ v: r, l: (r / 1000) + "k" }));
    for (let j = 0; j < NC; j++) { const pts = M.rows.map((r, i) => [r, afData(i, j)]); o.series.push({ pts, color: pal[j % 11], ax: 0, w: j === AFS.col ? 5 : 2, alpha: j === AFS.col ? 1 : .35, dots: j === AFS.col }); }
    if (L) o.marker = { x: clamp(L.rpm, o.xmin, o.xmax), color: "#fff" };
  }
  drawChart(cv, o);
}
function draw3d(cv) {
  const P = prepCanvas(cv); if (!P) return; const { c, w, h } = P, M = S.map, K = KIND[AFS.kind]; const [NR, NC] = afDims();
  const val = (i, j) => { const v = afData(i, j); return v == null ? null : v; };
  const ht = v => v == null ? 0 : (AFS.kind === "afr" ? (K.hi - v) / (K.hi - K.lo) : (v - K.lo) / (K.hi - K.lo)) * 7.5;
  const yaw = AFS.yaw, cy = Math.cos(yaw), sy = Math.sin(yaw), pit = 0.62, sc = Math.min(w, h * 1.5) / 16;
  const pr = (j, i, y) => { const X = (j / (NC - 1) - 0.5) * 10, Z = (i / (NR - 1) - 0.5) * 10, x = X * cy - Z * sy, z = X * sy + Z * cy; return [w / 2 + x * sc * 1.35, h * 0.52 + (z * Math.sin(pit) - y * Math.cos(pit)) * sc * 1.1, z]; };
  const quads = [];
  for (let i = 0; i < NR - 1; i++) for (let j = 0; j < NC - 1; j++) {
    const vs = [val(i, j), val(i, j + 1), val(i + 1, j + 1), val(i + 1, j)], have = vs.filter(v => v != null);
    const mv = have.length ? have.reduce((x, y) => x + y, 0) / have.length : null, hh = vs.map(v => ht(v == null ? mv : v));
    const p = [pr(j, i, hh[0]), pr(j + 1, i, hh[1]), pr(j + 1, i + 1, hh[2]), pr(j, i + 1, hh[3])];
    quads.push({ p, z: (p[0][2] + p[1][2] + p[2][2] + p[3][2]) / 4, v: have.length ? have.reduce((a, b) => a + b, 0) / have.length : null });
  }
  quads.sort((a, b) => a.z - b.z);
  c.lineJoin = "round";
  quads.forEach(q => { c.beginPath(); q.p.forEach((p, k) => k ? c.lineTo(p[0], p[1]) : c.moveTo(p[0], p[1])); c.closePath(); c.fillStyle = q.v == null ? (cfg.day ? "#dfe6f2" : "#0b1320") : K.col(q.v); c.fill(); c.strokeStyle = cfg.day ? "#ffffffaa" : "#000a"; c.lineWidth = 1; c.stroke(); });
  const cur = liveCell(); if (cur) { const p = pr(cur[1], cur[0], ht(val(cur[0], cur[1])) + .25); c.fillStyle = dc("#fff"); c.beginPath(); c.arc(p[0], p[1], 9, 0, 7); c.fill(); c.strokeStyle = cfg.day ? "#fff" : "#000"; c.lineWidth = 3; c.stroke(); }
  c.fillStyle = dc("#cfd8ea"); c.font = "600 19px system-ui"; c.textAlign = "left"; c.fillText(T("ลากนิ้วเพื่อหมุน  •  แกนหน้า = RPM 1000→12000 , แกนข้าง = TPS 0→72.5  •  สูง = ") + (AFS.kind === "afr" ? T("หนา (AF ต่ำ)") : T("ค่าสูง")), 14, h - 12);
}
function renderAfNote() {
  const M = S.map, st = S.st || {}; if (!M) { put("afNote", T("ยังไม่ได้รับตารางจากเกจ")); return; }
  const e = document.getElementById("afNote");
  const s = T("ช่องที่มีข้อมูล ") + (M.cells || 0) + T(" | ตัวอย่าง ") + (M.pts || 0) + " | " + (st.rec ? T("● กำลังบันทึกแมพที่เกจ") : T("○ หยุดบันทึกแมพ")) + T(" | ช่องว่าง (–) = ยังไม่มีข้อมูล");
  if (e.textContent !== s) e.textContent = s;
}
function renderAf() {
  renderAfHead(); renderAfNote();
  $("#afRecT").textContent = S.st.rec ? "REC ON" : "REC";
  if (AFS.tab === "table") renderAfTable(); else renderAfChart();
}
function setAfTab(t) {
  AFS.tab = t;
  $$("#afSide .sb").forEach(b => b.classList.toggle("on", b.dataset.af === t));
  $("#afTable").style.display = t === "table" ? "grid" : "none";
  $("#afChartBox").style.display = t === "table" ? "none" : "block";
  const pick = $("#afPick");
  if (t === "tps" || t === "rpm") {
    const M = S.map || { rows: AF_ROWS, cols: AF_COLS };
    const arr = t === "tps" ? M.rows : M.cols, sel = t === "tps" ? AFS.row : AFS.col;
    pick.innerHTML = '<span style="align-self:center;font-weight:700;margin-right:4px">' + (t === "tps" ? "RPM:" : "TPS:") + "</span>" + arr.map((v, i) => '<button class="chip' + (i === sel ? " on" : "") + '" data-i="' + i + '">' + (t === "tps" ? v : afTpsTxt(v)) + "</button>").join("");
    pick.style.display = "flex";
  } else pick.style.display = "none";
  S.dirty = true; if (t !== "table") setTimeout(renderAf, 30);
}
function initAf() {
  build)NATHTML"
R"NATHTML(AfTable();
  $$("#afSide .sb").forEach(b => b.onclick = () => setAfTab(b.dataset.af));
  $("#afPick").onclick = e => { const b = e.target.closest("button"); if (!b) return; if (AFS.tab === "tps") AFS.row = +b.dataset.i; else AFS.col = +b.dataset.i; setAfTab(AFS.tab); };
  $$("#afKind .chip").forEach(b => b.onclick = () => { AFS.kind = b.dataset.k; $$("#afKind .chip").forEach(x => x.classList.toggle("on", x === b)); if (AFS.cells) AFS.cells.forEach(r => r.forEach(e => e._k = null)); S.dirty = true; });
  $("#afRec").onclick = () => { gset("rec", S.st.rec ? 0 : 1); toast(S.st.rec ? T("เริ่มบันทึกแมพที่เกจ") : T("หยุดบันทึกแมพ (เกจเซฟลงหน่วยความจำ)")); };
  $("#afSave").onclick = () => { send("P ms 1"); toast(T("สั่งเกจเซฟแมพลงหน่วยความจำแล้ว")); };
  $("#afClr").onclick = async () => { if (await confirmBox(T("ล้างตารางแมพที่เกจบันทึกไว้ทั้งหมด?"), T("ล้างแมพ"))) { gset("mc", 1); setTimeout(() => send("Q m"), 400); toast(T("ล้างแมพแล้ว")); } };
  let drag = null; const cv = $("#afCv");
  cv.addEventListener("pointerdown", e => { drag = { x: e.clientX, yaw: AFS.yaw }; cv.setPointerCapture(e.pointerId); });
  cv.addEventListener("pointermove", e => { if (drag && AFS.tab === "3d") { AFS.yaw = drag.yaw + (e.clientX - drag.x) / 160 / APPSCALE; S.dirty = true; } });
  cv.addEventListener("pointerup", () => { drag = null; });
  window.onMap = () => { if (S.page === "afmap") { buildAfTableIfNeeded(); } S.dirty = true; };
}
function buildAfTableIfNeeded() { if (S.map) AFS.col = Math.min(AFS.col, S.map.cols.length - 1); /* หัวตารางใช้ค่าจากเกจ: ถ้าแกนต่างจากที่สร้างไว้ให้สร้างใหม่ */
  const M = S.map; if (!M) return; const sig = M.rows.join() + "/" + M.cols.join();
  if (AFS.sig !== sig) { AFS.sig = sig; buildAfTable(); }
}

/* ============================================================
   DTC
   ============================================================ */
const SAE = { "1-1": ["P0107", "MAP Sensor Circuit Low"], "1-2": ["P0108", "MAP Sensor Circuit High"], "7-1": ["P0117", "Engine Coolant Temp Sensor Circuit Low"], "7-2": ["P0118", "Engine Coolant Temp Sensor Circuit High"],
  "8-1": ["P0122", "Throttle Position Sensor Circuit Low"], "8-2": ["P0123", "Throttle Position Sensor Circuit High"], "9-1": ["P0112", "Intake Air Temp Sensor Circuit Low"], "9-2": ["P0113", "Intake Air Temp Sensor Circuit High"],
  "11-1": ["P0500", "Vehicle Speed Sensor"], "12-1": ["P0201", "Injector #1 Circuit"], "29-1": ["P0505", "Idle Air Control Valve (IACV)"], "33-2": ["P0605", "ECU Memory (EPROM) Error"],
  "54-1": ["54-1", "Bank Angle Sensor Low"], "57-1": ["57-1", "Over Heating"] };
function dtcInfo(d) { const m = SAE[d.c]; return m ? { code: m[0], desc: FW(m[1]), honda: d.c } : { code: d.c, desc: FW(d.d || "UNKNOWN (see manual)"), honda: d.c }; }
const DT = { tab: "dtc", last: { rd: 0, cl: 0, rs: 0 } };
function renderDtcList() {
  const D = S.dtc, al = $("#dtcAlert"), list = $("#dtcList");
  let html = "";
  if (!D || !D.valid) { al.className = "dtcalert"; $("#dtcAlertT").textContent = S.link === "on" ? (D && D.rd === 1 ? T("กำลังอ่านรหัส…") : T("ยังไม่ได้อ่านรหัส (กด อ่านรหัส)")) : T("ยังไม่ได้เชื่อมต่อเกจ"); al.firstChild.innerHTML = svgIcon("warn"); }
  else if (D.cur.length) { al.className = "dtcalert"; al.firstChild.innerHTML = svgIcon("warn"); $("#dtcAlertT").textContent = T("พบรหัสความผิดปกติ ") + D.cur.length + T(" รายการ"); }
  else { al.className = "dtcalert ok"; al.firstChild.innerHTML = svgIcon("check"); $("#dtcAlertT").textContent = T("ไม่พบรหัสความผิดปกติ"); }
  if (D && D.valid) {
    D.cur.forEach(d => { const x = dtcInfo(d); html += '<div class="dtcrow"><div class="dtccode num">' + x.code + '</div><div class="dtcvl"></div><div class="dtcdesc">' + x.desc + T("<small>รหัส Honda ") + x.honda + "</small></div></div>"; });
    if (D.his.length) html += T('<div class="note" style="padding-top:10px">ประวัติรหัสที่เคยเกิด: ') + D.his.map(d => { const x = dtcInfo(d); return x.code + " (" + x.desc + ")"; }).join(" , ") + "</div>";
  }
  if (list._h !== html) { list.innerHTML = html; list._h = html; }
  const n = D && D.valid ? D.cur.length : 0, b = $("#dtcBadge"); b.style.display = n ? "block" : "none"; b.textContent = n;
}
function onDtcMsg(o) {
  const msg = { rd: [T("กำลังอ่านรหัส…"), T("อ่านรหัสสำเร็จ"), T("อ่านไม่สำเร็จ (ECU ไม่ตอบ)")], cl: [T("กำลังลบรหัส…"), T("ลบรหัสสำเร็จ"), T("ลบไม่สำเร็จ")], rs: [T("กำลังรีเซ็ต ECU…"), T("รีเซ็ต ECU สำเร็จ"), T("รีเซ็ตไม่สำเร็จ")] };
  ["rd", "cl", "rs"].forEach(k => { if (o[k] !== DT.last[k]) { if (o[k] === 1) toast(msg[k][0]); else if (o[k] === 2 || o[k] === 3) { if (DT.last[k] === 1) toast(msg[k][o[k] - 1]); } DT.last[k] = o[k]; } });
  S.dirty = true;
}
const SENS_ROWS = [
  [T("รอบเครื่อง (RPM)"), L => fx(L.rpm, 0)], [T("TPS (องศา ECU 0-72.5)"), L => fx(L.tps, 1)], ["TPS (%)", L => fx(tpsPct(L), 1)], ["TPS (V)", L => fx(L.tv, 2)],
  [T("อุณหภูมิเครื่อง ECT/EOT (°C)"), L => fx(L.eot, 1)], [T("แบตเตอรี่ (V)"), L => fx(L.bat, 1)], ["O2 (V)", L => fx(L.o2, 2)], [T("AF (อัตราส่วนผสม)"), L => fx(L.af, 1)],
  ["LTFT (%)", L => sgn(trimPct(L.lt), 1)], ["STFT (%)", L => sgn(trimPct(L.st), 1)], [T("หัวฉีด (ms)"), L => fx(L.inj, 2)], [T("หัวฉีด Duty (%)"), L => fx(L.duty, 1)],
  [T("จุดระเบิด (° ก่อน TDC)"), L => fx(L.spk, 1)], ["MAP (kPa)", L => isNum(L.map) ? fx(L.map, 1) : "--"], ["IAT (°C)", L => isNum(L.iat) ? fx(L.iat, 1) : "--"],
  [T("โหมด ECU (MMODE)"), L => String(L.md)], [T("เกียร์ว่าง"), L => L.belt ? T("สายพาน") : L.d1 === 0 ? "--" : L.nt ? T("ใช่") : T("ไม่")], ["SCS", L => L.d1 === 0 ? "--" : L.scs ? "ON" : "OFF"], [T("ปั๊มน้ำมัน"), L => L.d1 === 0 ? "--" : L.pmp ? "ON" : "OFF"]];
function renderDtcSens() {
  const L = live(), box = $("#dtcSens");
  if (!box._b) { box._b = 1; box.innerHTML = SENS_ROWS.map((r, i) => '<div class="kv"><span>' + r[0] + '</span><b id="ds' + i + '">--</b></div>').join(""); }
  SENS_ROWS.forEach((r, i) => put("ds" + i, L ? r[1](L) : "--"));
}
function renderDtc() {
  const L = live();
  renderDtcList();
  put("rO2", L ? fx(L.o2, 2) : "--"); put("rEct", L ? fx(L.eot, 0) : "--", L && L.ta ? "#ff3b3b" : "#2cf53a");
  put("rIat", L && isNum(L.iat) ? fx(L.iat, 0) : "--"); put("rMap", L && isNum(L.map) ? fx(L.map, 1) : "--");
  put("rBat", L ? fx(L.bat, 1) : "--", L ? batColor(L.bat) : "#6b7c96"); put("rPmp", L && L.d1 !== 0 ? (L.pmp ? "ON" : "OFF") : "--");
  if (DT.tab === "sens") renderDtcSens();
  if (DT.tab === "ft") {
    const hs = S.hist, t0 = hs.length ? hs[hs.length - 1].t : 0, pts = k => hs.map(p => [(p.t - t0) / 1000, p[k]]);
    drawChart($("#ftCv"), { xmin: -60, xmax: 0, xticks: tk(-60, 0, 10, v => v + "s"), axes: [{ min: -20, max: 20, ticks: tk(-20, 20, 10, v => (v > 0 ? "+" : "") + v + "%"), color: "#cfd8ea" }], series: [{ pts: pts("lt"), color: "#36f902", ax: 0 }, { pts: pts("st"), color: "#39cdfc", ax: 0 }], pad: { l: 80, r: 24, t: 20 } });
    put("ftNow", L ? "LTFT " + sgn(trimPct(L.lt), 1) + "%   STFT " + sgn(trimPct(L.st), 1) + "%" : "--");
  }
  if (DT.tab === "o2") {
    const hs = S.hist, t0 = hs.length ? hs[hs.length - 1].t : 0, pts = (k, f) => hs.map(p => [(p.t - t0) / 1000, f ? f(p[k]) : p[k]]);
    drawChart($("#o2Cv"), { xmin: -60, xmax: 0, xticks: tk(-60, 0, 10, v => v + "s"), axes: [{ min: 0, max: 1, ticks: tk(0, 1, .25, v => v.toFixed(2)), color: "#ffe500" }, { min: 10, max: 20, ticks: tk(10, 20, 2.5, v => v.toFixed(1)), color: "#39cdfc" }],
      series: [{ pts: pts("o2"), color: "#ffe500", ax: 0 }, { pts: pts("af"), color: "#39cdfc", ax: 1 }], pad: { l: 80, r: 80, t: 20 } });
    put("o2Now", L ? "O2 " + fx(L.o2, 2) + " V   AF " + fx(L.af, 1) : "--");
  }
}
function setDtTab(t) {
  DT.tab = t; $$("#dtcSide .sb").forEach(b => b.classList.toggle("on", b.dataset.dt === t));
  ["dtc", "sens", "ft", "o2"].forEach(k => $("#dtcTab-" + k).style.display = k === t ? "flex" : "none"); S.dirty = true;
}
function initDtc() {
  $$("#dtcSide .sb").forEach(b => b.onclick = () => setDtTab(b.dataset.dt));
  $("#dtcRead").onclick = () => { if (S.link !== "on") return toast(T()NATHTML"
R"NATHTML("ยังไม่ได้เชื่อมต่อเกจ")); send("C r"); setTimeout(() => send("Q d"), 600); };
  $("#dtcClear").onclick = async () => { if (S.link !== "on") return toast(T("ยังไม่ได้เชื่อมต่อเกจ")); if (await confirmBox(T("ลบรหัสความผิดปกติ (DTC) ออกจาก ECU?"), T("ลบ DTC"))) { send("C c"); setTimeout(() => send("Q d"), 900); } };
  window.onDtc = o => { S.dtc = o; onDtcMsg(o); };
  setInterval(() => { if (S.page === "dtc" && S.link === "on") send("Q d"); }, 1500);
  setInterval(() => { if (S.page === "afmap" && S.link === "on") send("Q m"); }, 2500);
  setInterval(() => { if (S.link === "on" && S.page !== "dtc") send("Q d"); }, 15000);   // ให้ป้ายตัวเลข DTC ที่ปุ่มเมนูอัปเดต
}

/* ============================================================
   SENSORS (หน้าเมนู)
   ============================================================ */
const SC = [
  [T("เครื่องยนต์")], ["RPM", L => fx(L.rpm, 0), "rpm", L => L.rpm / cfg.rpmMax, "#39cdfc"], ["TPS", L => fx(tpsPct(L), 1), "%", L => tpsPct(L) / 100, "#ffe500"],
  ["TPS (V)", L => fx(L.tv, 2), "V", L => L.tv / 5, "#ffe500"], [T("อุณหภูมิเครื่อง"), L => fx(L.eot, 0), "°C", L => L.eot / 130, L => eotColor(L.eot)],
  [T("น้ำมัน / ไอเสีย")], ["AF", L => fx(L.af, 1), "", L => (20 - L.af) / 10, L => afColor(L.af)], ["O2", L => fx(L.o2, 2), "V", L => L.o2, "#ffe500"],
  ["LTFT", L => sgn(trimPct(L.lt), 1), "%", L => (trimPct(L.lt) + 25) / 50, "#36f902"], ["STFT", L => sgn(trimPct(L.st), 1), "%", L => (trimPct(L.st) + 25) / 50, "#39cdfc"],
  [T("หัวฉีด"), L => fx(L.inj, 2), "ms", L => L.inj / 10, "#fb6737"], [T("Duty หัวฉีด"), L => fx(L.duty, 1), "%", L => L.duty / 100, "#fb6737"],
  [T("จุดระเบิด"), L => fx(L.spk, 1), "°", L => L.spk / 45, "#ffdd01"], ["MAP", L => isNum(L.map) ? fx(L.map, 1) : "--", "kPa", L => (L.map || 0) / 110, "#37dbff"],
  [T("ไฟ / อื่น ๆ")], [T("แบตเตอรี่"), L => fx(L.bat, 1), "V", L => (L.bat - 8) / 8, L => batColor(L.bat)], ["IAT", L => isNum(L.iat) ? fx(L.iat, 0) : "--", "°C", L => (L.iat || 0) / 80, "#39cdfc"],
  [T("ความเร็ว (GPS)"), () => { const g = gpsKmh(); return g != null ? String(Math.round(g)) : "--"; }, "km/h", () => (gpsKmh() || 0) / 200, "#fff"],
  [T("ปั๊มน้ำมัน"), L => L.d1 === 0 ? "--" : L.pmp ? "ON" : "OFF", "", L => L.pmp ? 1 : 0, "#2cf53a"], [T("เกียร์ว่าง"), L => L.belt ? T("สายพาน") : L.d1 === 0 ? "--" : L.nt ? T("ว่าง") : T("ติดเกียร์"), "", L => L.nt ? 1 : 0, "#ffd400"],
  ["SCS", L => L.d1 === 0 ? "--" : L.scs ? "ON" : "OFF", "", L => L.scs ? 1 : 0, "#2cf53a"], [T("โหมด ECU"), L => L.bn || L.md > 1 ? T("เด้ง M") + L.md : "M" + L.md, "", L => L.md / 4, L => L.bn ? "#ff9a1f" : "#d608f7"]];
let sensBuilt = false;
function renderSensors() {
  const g = $("#sGrid");
  if (!sensBuilt) {
    sensBuilt = true;
    g.innerHTML = SC.map((c, i) => c.length === 1 ? '<div class="shead">' + c[0] + "</div>" : '<div class="scard"><div class="k">' + c[0] + '</div><div class="v num"><span id="sv' + i + '">--</span><small>' + c[2] + '</small></div><div class="bar"><i id="sb' + i + '"></i></div></div>').join("") +
      T('<div class="box sinfo"><div class="kv"><span>รหัส ECU</span><b id="siId">--</b></div><div class="kv"><span>จำนวนแฟลช ECU</span><b id="siFl">--</b></div><div class="kv"><span>อัตราอ่าน ECU</span><b id="siRt">--</b></div><div class="kv"><span>ข้อผิดพลาดการอ่าน</span><b id="siEr">--</b></div></div>');
  }
  const L = live(), st = S.st || {};
  SC.forEach((c, i) => {
    if (c.length === 1) return;
    const col = L ? (typeof c[4] === "function" ? c[4](L) : c[4]) : "#5c6b82";
    put("sv" + i, L ? c[1](L) : "--", col);
    const b = document.getElementById("sb" + i); if (b) { const w = L ? clamp(c[3](L), 0, 1) * 100 : 0; b.style.width = w.toFixed(0) + "%"; b.style.background = col; }
  });
  put("siId", (st.id || "--") + (st.mdl ? "  " + st.mdl : "")); put("siFl", st.fl >= 0 ? String(st.fl) : "--"); put("siRt", st.rate != null ? fx(st.rate, 1) + " Hz" : "--"); put("siEr", st.err != null ? String(st.err) : "--");
}

/* ============================================================
   หน้า GPS : ความเร็ว GPS ใหญ่ + MAX/เฉลี่ย/ระยะทริป/เวลา + กราฟ 60 วินาที + ดาวเทียม
   เลือกแหล่งความเร็ว (อัตโนมัติ/ECU/มือถือ/โมดูล) + สถานะโมดูล NEO-6M ที่เกจ + GPS มือถือ
   ค่าจาก : S.st (gok gfx gsat spd) , S.live.gs (ความเร็วจากโมดูล) , S.gps (มือถือ) , GPSX (สถิติ — 01-core.js)
   ============================================================ */
function gpsSeenNew() { LS.set("nat.gpsSeen", "1"); const e = document.getElementById("gpsNew"); if (e) e.style.display = "none"; }
function gpsFmtTime(s) { s = Math.floor(s); const h = Math.floor(s / 3600), m = Math.floor(s / 60 % 60), x = s % 60; return h ? h + ":" + pad2(m) + ":" + pad2(x) : Math.floor(s / 60) + ":" + pad2(x); }
function gpsGraph(svg, hist) {
  const W = 520, H = 150, n = hist.length;
  if (n < 2) { if (svg._h !== "") { svg.innerHTML = ""; svg._h = ""; } return; }
  const top = Math.max(60, Math.ceil(Math.max.apply(null, hist) / 20) * 20), X = i => (W - (n - 1 - i) * (W / 59)), Y = v => H - 6 - (v / top) * (H - 14);
  let d = ""; hist.forEach((v, i) => { d += (i ? "L" : "M") + X(i).toFixed(1) + " " + Y(v).toFixed(1); });
  const x0 = X(0).toFixed(1), h = '<defs><linearGradient id="gpFill" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#37dbff" stop-opacity=".45"/><stop offset="1" stop-color="#37dbff" stop-opacity="0"/></linearGradient></defs>' +
    '<path d="' + d + "L" + W + " " + H + "L" + x0 + " " + H + 'Z" fill="url(#gpFill)"/><path d="' + d + '" fill="none" stroke="#37dbff" stroke-width="3" stroke-linejoin="round" vector-effect="non-scaling-stroke"/>';
  if (svg._h !== h) { svg.innerHTML = h; svg._h = h; }
}
function renderGps() {
  const st = S.st || {}, L = S.live, on = S.link === "on" && !!L && nowMs() - S.liveT < 2500;
  const src = st.spd || 0, gok = !!st.gok, gfx = !!st.gfx, sats = gok ? (st.gsat || 0) : 0;
  const phOk = (S.gps.state === "ok") && S.gps.kmh != null && nowMs() - S.gps.t < 3500;
  const gs = on && L.gs != null ? L.gs : null;
  const useMod = src === 3 || (src === 0 && gfx), usePh = src === 2 || (src === 0 && !gfx && phOk), useEcu = src === 1 || (src === 0 && !gfx && !phOk);
  // หัว
  const pill = $("#gpPill"), pc = gfx ? "ok" : (gok ? "wait" : (phOk ? "ok" : "bad"));
  pill.className = "gppill " + pc;
  put("gpPillT", gfx ? T("ล็อกแล้ว · ") + sats + T(" ดาว") + (st.ghz > 0 ? " · " + st.ghz.toFixed(1) + " Hz" : "") : gok ? T("กำลังหาดาว… ") + sats + T(" ดาว") : phOk ? T("GPS มือถือใช้งานได้") : T("ไม่พบสัญญาณ GPS"));
  // ความเร็ว
  const g = gpsKmh();
  put("gpSpd", g != null ? String(Math.round(g)) : "--");
  put("gpTag", useMod ? T("โมดูล GPS") : usePh ? T("GPS มือถือ") : useEcu ? "ECU" : "--");
  put("gpMax", GPSX.max >= 0.5 ? String(Math.round(GPSX.max)) : "--");
  const avg = GPSX.avg != null ? GPSX.avg : (GPSX.time > 5 ? GPSX.dist / GPSX.time * 3600 : null);
  put("gpAvg", avg != null ? String(Math.round(avg)) : "--");
  put("gpDist", GPSX.dist.toFixed(1)); put("gpTime", gpsFmtTime(GPSX.time));
  gpsGraph($("#gpGraph"), GPSX.hist);
  // ดาวเทียม
  const box = $("#gpSats");
  if (!box._b) { box._b = 1; box.innerHTML = Array.from({ length: 12 }, (_, i) => '<i id="gsat' + i + '"></i>').join(""); }
  for (let i = 0; i < 12; i++) { const e = document.getElementById("gsat" + i), v = i < sats; if (e._v !== v) { e._v = v; e.classList.toggle("on", v); } }
  const chip = (id, v) => { const e = document.getElementById(id); if (e._v !== v) { e._v = v; e.classList.toggle("on", v); } };
  chip("gcFound", gok); chip("gcSearch", gok && (sats > 0 || gfx)); chip("gcLock", gfx);
  // แหล่งความเร็ว
  $$("#gpSrc button").forEach(b => { const v = +b.dataset.v === src; if (b._v !== v) { b._v = v; b.classList.toggle("on", v); } });
  // โมดูล
  put("gmSt", gfx ? T("ล็อกแล้ว") : gok ? T("กำลังหาดาว…") : T("ไม่พบโมดูล"), gfx ? "#2cf53a" : gok ? "#ffd400" : "#ff3b3b");
  put("gmSpd", gs != null ? String(gs) : "--");
  put("gmHz", gok && st.ghz != null && st.ghz > 0 ? st.ghz.toFixed(1) : "--");
  const mu = $("#gmUse"), mt = use)NATHTML"
R"NATHTML(Mod ? T("ใช้อยู่") : T("สำรอง"); put("gmUse", mt); mu.classList.toggle("on", useMod);
  // มือถือ
  put("gpSt", phOk ? T("ทำงาน") : (GPSTXT[S.gps.state] || "--"), phOk ? "#2cf53a" : "#ffd400");
  put("gpAcc", phOk && S.gps.acc ? "± " + Math.round(S.gps.acc) + " m" : "--");
  put("gpPhSpd", phOk ? String(Math.round(S.gps.kmh)) : "--");
}
function initGps() {
  if (LS.get("nat.gpsSeen")) { const e = document.getElementById("gpsNew"); if (e) e.style.display = "none"; }
  $("#gpSrc").onclick = e => { const b = e.target.closest("button"); if (!b) return; if (S.link !== "on") return toast(T("ยังไม่ได้เชื่อมต่อเกจ")); gset("spd", +b.dataset.v); };
  $("#gpReset").onclick = () => { gpsxReset(true); toast(T("รีเซ็ต MAX / ระยะทริปแล้ว (เกจล้าง MAX ที่หน้า R4 ด้วย)")); };
}

/* ---------- หน้าแดร็ก : เก็บผลจับเวลาอัตโนมัติของเกจ 5 รอบ แล้วเทียบรอบที่ดีที่สุด ----------
   กดเริ่ม (ARM) ที่จอเกจ ; เกจจับเวลา (L.dg = [สถานะ,มี GPS,เวลา,ระยะ,0-60,0-100,201m,402m,...]) ; แอปบันทึกผลเอง */
const LAP_N = 5, LAP_NAME = ["0-60", "0-100", "201 m", "402 m"];
const LAP = { runs: [], m: 2, prev: null, html: "", gauge: false };   // gauge = รายการมาจากที่เกจบันทึกไว้
function lapSave() { LS.set("nat.lap", JSON.stringify({ runs: LAP.runs, m: LAP.m, gauge: LAP.gauge })); }
function lapSync() {                             // เกจรุ่นใหม่ส่ง st.dl : ใช้รายการของเกจเป็นหลัก
  const dl = S.link === "on" && S.st && Array.isArray(S.st.dl) ? S.st.dl : null;
  if (!dl) return false;
  if (!LAP.gauge || JSON.stringify(dl) !== JSON.stringify(LAP.runs)) { LAP.runs = dl.slice(0, LAP_N); LAP.gauge = true; lapSave(); S.dirty = true; }
  return true;
}
function lapClear() {
  if (LAP.gauge) {
    if (S.link !== "on") return toast("ต้องต่อกับเกจก่อน จึงจะล้างรอบที่บันทึกในเกจได้");
    send("D c"); if (S.st) S.st.dl = [];
  }
  LAP.runs = []; lapSave(); S.dirty = true;
}
function lapTick() {
  const fromGauge = lapSync();
  const L = S.link === "on" && S.live && nowMs() - S.liveT < 2500 ? S.live : null, dg = L && L.dg;
  if (!dg) return null;                          // หลุดชั่วคราว : จำสถานะเดิมไว้
  const st = dg[0], prev = LAP.prev;
  LAP.prev = st;
  if (fromGauge) return dg;                      // เกจบันทึกเอง แอปไม่บันทึกซ้ำ
  LAP.gauge = false;
  // บันทึกเฉพาะรอบที่เห็นว่าเพิ่งจบ (ARM/วิ่ง -> จบ) : ผลเก่าที่ค้างบนเกจตอนเปิดแอปไม่นับ
  if (st === 3 && (prev === 1 || prev === 2)) {
    const res = dg.slice(4, 8);
    if (LAP.runs.length >= LAP_N) toast("ครบ " + LAP_N + " รอบแล้ว รอบนี้ไม่ได้บันทึก กดเริ่มชุดใหม่ก่อน");
    else if (res[LAP.m] >= 0) {
      LAP.runs.push(res); lapSave();
      toast("บันทึกรอบ " + LAP.runs.length + " : " + res[LAP.m].toFixed(2) + " วิ");
    } else toast("ไม่ถึง " + LAP_NAME[LAP.m] + " ไม่นับรอบนี้");
  }
  return dg;
}
function renderLap(dg) {
  const m = LAP.m, v = LAP.runs.map(r => r[m]).filter(x => x >= 0), best = v.length ? Math.min(...v) : null;
  const f = x => x >= 0 ? x.toFixed(2) : "--.--";
  const stat = !dg ? "ยังไม่ได้เชื่อมต่อเกจ" : dg[1] !== 1 ? "รอสัญญาณความเร็ว (GPS)" : dg[0] === 2 ? "กำลังจับเวลา…"
    : LAP.runs.length >= LAP_N && !LAP.gauge ? "ครบ " + LAP_N + " รอบแล้ว" : dg[0] === 1 ? "พร้อม ออกตัวได้" : "จอดนิ่ง แล้วแตะ ARM ที่จอเกจ";
  $("#lapStat").textContent = stat;
  $("#lapClock").textContent = dg && dg[0] >= 2 ? dg[2].toFixed(2) : "0.00";
  $("#lapGo").style.display = LAP.runs.length >= LAP_N ? "" : "none";
  $$("#lapTabs .tabb").forEach(b => b.classList.toggle("on", +b.dataset.m === m));
  let h = "";
  for (let i = 0; i < LAP_N; i++) {
    const r = LAP.runs[i], x = r ? r[m] : -1, top = x >= 0 && x === best;
    h += '<div class="lapRow' + (top ? " best" : "") + '"><div class="n">รอบ ' + (i + 1) + (top ? " ★ ดีที่สุด" : "") +
      '<small>' + (r ? LAP_NAME.map((n, k) => n + ": " + f(r[k])).join(" · ") : "ยังไม่มีผล") + '</small></div><div class="d">' +
      (x >= 0 && !top ? "+" + (x - best).toFixed(2) : "") + '</div><div class="t num">' + f(x) + '</div></div>';
  }
  if (h !== LAP.html) $("#lapList").innerHTML = LAP.html = h;
}
function initLap() {
  try {
    const d = JSON.parse(LS.get("nat.lap") || "null");
    if (d && Array.isArray(d.runs)) { LAP.runs = d.runs.slice(0, LAP_N); LAP.m = d.m >= 0 && d.m < 4 ? d.m : 2; LAP.gauge = !!d.gauge; }
  } catch (e) { }
  $$("#lapTabs .tabb").forEach(b => b.onclick = () => { LAP.m = +b.dataset.m; lapSave(); S.dirty = true; });
  $("#lapGo").onclick = async () => { if (await confirmBox("เริ่มชุดใหม่? ผลทั้ง " + LAP_N + " รอบจะถูกลบ", "เริ่มชุดใหม่")) lapClear(); };
  $("#lapClr").onclick = async () => { if (await confirmBox("ล้างผลทั้ง " + LAP_N + " รอบ?", "ล้างผล")) lapClear(); };
}

/* ============================================================
   หน้า R1 - R4 (เกจกลม · การ์ด+หน้าปัด · A/F ครึ่งวง · DRAG) — ชื่อที่เห็นเรียงใหม่ ; รหัสภายในยังเป็น r1 / r1p / r3 / r4 — วาดตามภาพต้นแบบเดียวกับที่เกจ
   ค่ามาจากค่าสดของเกจ (L) ; ความเร็วใช้ GPS มือถือ ; สีเปลี่ยนตามโหมดกลางวันของแอป (ตัวแปร --r* ใน app.css)
   หน้าเกจ: R1=17  R3=21  (ปุ่ม T("ดูบนเกจ") ส่งคำสั่ง G)
   ============================================================ */
const RNAME = { r0: "R0", r1: "R1", r1p: "R2", r3: "R3", r4: "R4", r5: "R5", r6: "R6", r7: "R7", r8: "R8", r9: "R9", r10: "R10", r11: "R11", r12: "R12" };
const RP = { tab: "r1", els: {}, built: {} };
const R_RED = 8500;                                      // เรดไลน์เดียวกับเฟิร์มแวร์ (RPM_REDLINE)
const R_GAUGE_PAGE = { r0: 0, r1: 17, r1p: 25, r3: 21, r4: 23 };
const RTABS = ["r0", "r1", "r1p", "r3", "r4"];                      // แท็บทั้งหมด (02z-zpages.js เพิ่ม r5..r12)
const rE = id => RP.els[id] || (RP.els[id] = { el: document.getElementById(id) });
function rTxt(id, t) { const e = rE(id); if (e.el && e.v !== t) { e.el.textContent = t; e.v = t; } }
function rAttr(id, a, v) { const e = rE(id), k = "a_" + a; if (e.el && e[k] !== v) { e.el.setAttribute(a, v); e[k] = v; } }
const rRad = d => d * Math.PI / 180;
const rPt = (cx, cy, r, deg) => [cx + r * Math.cos(rRad(deg)), cy + r * Math.sin(rRad(deg))];
const r1f = n => n.toFixed(1);
function rArc(cx, cy, r, a0, a1) {                       // เส้นโค้งตามเข็มนาฬิกาบนจอ (องศาวัดจากแกน +x ลงล่างเป็นบวก)
  const p = rPt(cx, cy, r, a0), q = rPt(cx, cy, r, a1);
  return "M" + r1f(p[0]) + " " + r1f(p[1]) + "A" + r + " " + r + " 0 " + (a1 - a0 > 180 ? 1 : 0) + " 1 " + r1f(q[0]) + " " + r1f(q[1]);
}
function rRing(cx, cy, r0, r1, a0, a1) {                 // ชิ้นวงแหวนทึบ
  const a = rPt(cx, cy, r1, a0), b = rPt(cx, cy, r1, a1), c = rPt(cx, cy, r0, a1), d = rPt(cx, cy, r0, a0), L = a1 - a0 > 180 ? 1 : 0;
  return "M" + r1f(a[0]) + " " + r1f(a[1]) + "A" + r1 + " " + r1 + " 0 " + L + " 1 " + r1f(b[0]) + " " + r1f(b[1]) + "L" + r1f(c[0]) + " " + r1f(c[1]) + "A" + r0 + " " + r0 + " 0 " + L + " 0 " + r1f(d[0]) + " " + r1f(d[1]) + "Z";
}
const rN = v => Math.round(v).toLocaleString("en-US");
const rSpeed = L => {                                    // แหล่งความเร็วเดียวกับเกจ : 0 AUTO (โมดูล GPS > มือถือ > ECU) 1 ECU 2 มือถือ 3 โมดูล GPS
  const src = S.st && S.st.spd, ecu = L && isNum(L.spd) && L.spd > 0 ? L.spd : null, g = gpsKmh();
  if (src === 1) return ecu;
  if (src === 2) return (S.gps.kmh != null && nowMs() - S.gps.t < 3500) ? S.gps.kmh : null;
  if (src === 3) return (L && L.gs != null && S.link === "on" && nowMs() - S.liveT < 2000) ? L.gs : null;
  return g != null ? g : ecu;
};
const rRpmCol = r => r >= R_RED ? "#ff2a3a" : r >= 8000 ? "#ff9a1f" : "";                                  // สีตัวเลข RPM เหมือน colRpm ของเกจ
const rInj = v => isNum(v) ? (v < 10 ? v.toFixed(2) : v.toFixed(1)) : "--";                              // INJ : < 10 ms 2 ทศนิยม , อื่น ๆ 1 ทศนิยม
const rEctHot = L => !!L && (!!L.ta || (isNum(L.ect) ? L.ect : L.eot) >= 125);                           // เกจ : sEot >= EOT_CRIT (125) หรือเตือนอุณหภูมิ
const rAfrCol = a => !(a > 1) ? "" : a < 11 ? "#00c8ff" : a <= 16 ? "" : a <= 17.5 ? "#ffdc00" : "#fe9002";   // สี AFR หน้า R1 เหมือน rAfrCol ของเกจ
let r1Peak = 0;                          )NATHTML"
R"NATHTML(                                                                // รอบพีคใต้วง R1 : เกจรีเซ็ตเมื่อเข้าหน้า
const RCHECK = '';

/* ---------- R0 : หน้า HOME ของเกจ (ตำแหน่งตาม homeEnter/homeUpdate ใน src/ui.cpp , แถบ RPM ตาม gauge_pages5.inc) ---------- */
const R0_STRIP = ["#2f8cff", "#2f8cff", "#2f8cff", "#2f8cff", "#2f8cff", "#2f8cff", "#2f8cff", "#2fbf5a", "#ffc21a", "#ff4040", "#ff4040", "#ff4040"];
const R0_BODY = ["#0f4fb0", "#0f4fb0", "#0f4fb0", "#0f4fb0", "#0f4fb0", "#0f4fb0", "#0f4fb0", "#17893b", "#b9810a", "#be2024", "#be2024", "#be2024"];
const R0_CARDS = [["Spd", 6, 118, 74, "SPEED"], ["Af", 84, 118, 74, "AFR"], ["Ect", 162, 118, 74, "ECT C"], ["Tps", 240, 118, 74, "TPS %"],
  ["Bat", 6, 178, 60, "BAT V"], ["Inj", 68, 178, 60, "INJ ms"], ["Ign", 130, 178, 60, "IGN"], ["Map", 192, 178, 60, "MAP kPa"], ["Mode", 254, 178, 60, "MODE"]];
let r0Peak = 0;
function r0Arc(r0, r1, a0, a1) {
  const p = (r, a) => (98.875 + r * Math.sin(a * Math.PI / 180)).toFixed(2) + " " + (97.5 - r * Math.cos(a * Math.PI / 180)).toFixed(2);
  return "M" + p(r1, a0) + "A" + r1 + " " + r1 + " 0 0 1 " + p(r1, a1) + "L" + p(r0, a1) + "A" + r0 + " " + r0 + " 0 0 0 " + p(r0, a0) + "Z";
}
function r0Join(r0, r1, a0) {                              // ช่องโค้งสุดท้าย (4-5) : ตัดปลายตามแนวเฉียงของช่อง 5 ให้ห่างเท่าช่องอื่น (ตรงกับ r2Cov บนเกจ)
  const cx = 98.875, cy = 97.5, X = 101.075 - 2.25 + 0.28 * 44, u = X - cx, A = 1 + 0.28 * 0.28, B = -2 * (cy + 0.28 * u);
  const end = r => { const y = (-B - Math.sqrt(B * B - 4 * A * (u * u + cy * cy - r * r))) / (2 * A); return (X - 0.28 * y).toFixed(2) + " " + y.toFixed(2); };
  const p = r => (cx + r * Math.sin(a0 * Math.PI / 180)).toFixed(2) + " " + (cy - r * Math.cos(a0 * Math.PI / 180)).toFixed(2);
  return "M" + p(r1) + "A" + r1 + " " + r1 + " 0 0 1 " + end(r1) + "L" + end(r0) + "A" + r0 + " " + r0 + " 0 0 0 " + p(r0) + "Z";
}
function r0Bar(k, y0, y1, from, to) {                       // ช่องตรงเอียง ; from/to = สัดส่วนความกว้าง (ช่องคร่อมเรดไลน์แบ่งครึ่ง)
  const l = y => 101.075 + 29.75 * (k - 5) + 0.28 * (44 - y);
  return "M" + (l(y0) + 27.5 * from) + " " + y0 + "L" + (l(y0) + 27.5 * to) + " " + y0 + "L" + (l(y1) + 27.5 * to) + " " + y1 + "L" + (l(y1) + 27.5 * from) + " " + y1 + "Z";
}
function buildR0() {
  let s = '';
  for (let k = 0; k < 12; k++) {
    const a = -89.8 + 18.4 * k;
    const halves = k === 8 ? [[0, .5, "a", R0_STRIP[8], R0_BODY[8]], [.5, 1, "b", R0_STRIP[11], R0_BODY[11]]] : [[0, 1, "a", R0_STRIP[k], R0_BODY[k]]];
    halves.forEach(h => {
      const strip = k === 4 ? r0Join(71, 75.625, a) : k < 5 ? r0Arc(71, 75.625, a, a + 15.7) : r0Bar(k, 22, 26, h[0], h[1]);
      const body = k === 4 ? r0Join(53.125, 69.25, a) : k < 5 ? r0Arc(53.125, 69.25, a, a + 15.7) : r0Bar(k, 28, 44, h[0], h[1]);
      s += '<g id="r0K' + k + h[2] + '" opacity=".22"><path d="' + strip + '" fill="' + h[3] + '"/><path d="' + body + '" fill="' + h[4] + '"/></g>';
    });
  }
  for (let k = 0; k < 12; k++) {
    const a = (-89.8 + 18.4 * k) * Math.PI / 180;
    const x = k <= 4 ? 98.875 + 85.6 * Math.sin(a) : 101.075 + 29.75 * (k - 5) + 13.75 + 3.1, y = k <= 4 ? 97.5 - 85.6 * Math.cos(a) : 14;
    s += '<text x="' + x.toFixed(1) + '" y="' + (y + 3) + '" class="rt rTx2" text-anchor="middle" font-size="8">' + k + '</text>';
  }
  s += '<text id="r0Stat" x="8" y="12" class="rt rTx2" font-size="8.5">ECU OFFLINE</text><text id="r0Up" x="8" y="24" class="rt rTx2" font-size="8.5">00:00</text>';
  s += '<text x="232" y="55" class="rt rTx2" font-size="8">RPM MAX</text><text id="r0Peak" x="312" y="58" class="rt rTx" text-anchor="end" font-size="15">--</text>';
  s += '<text id="r0Rpm" x="188" y="102" class="rt rTx" text-anchor="middle" font-size="48">0</text><text x="317" y="108" class="rt rTx2" text-anchor="end" font-size="8">RPM</text>';
  R0_CARDS.forEach(c => {
    s += '<rect id="r0C' + c[0] + '" x="' + c[1] + '" y="' + c[2] + '" width="' + c[3] + '" height="54" rx="8" class="rCard"/>';
    s += '<text x="' + (c[1] + 5) + '" y="' + (c[2] + 13) + '" class="rt rLbl" font-size="9">' + c[4] + '</text>';
    s += '<text id="r0' + c[0] + '" x="' + (c[1] + c[3] - 5) + '" y="' + (c[2] + 46) + '" class="rt rTx" text-anchor="end" font-size="' + (c[3] > 60 ? 24 : 19) + '">--</text>';
  });
  s += '<rect x="226" y="44" width="94" height="18" fill="transparent" id="r0Hit"/>';
  return s;
}
function renderR0(L) {
  const ok = !!L, rpm = ok ? L.rpm : 0, sp = rSpeed(L), hot = rEctHot(L), ect = ok ? (isNum(L.ect) ? L.ect : L.eot) : null;
  for (let k = 0; k < 12; k++) {
    const on = rpm >= k * 1000 + (k === 0 ? 1 : 0);
    rAttr("r0K" + k + "a", "opacity", on ? "1" : ".22");
    if (k === 8) rAttr("r0K8b", "opacity", rpm >= R_RED ? "1" : ".22");
  }
  if (rpm > r0Peak) r0Peak = rpm;
  rTxt("r0Peak", r0Peak >= 1 ? zRpmTxt(r0Peak) : "--"); rE("r0Peak").el.style.fill = r0Peak >= 1 ? rRpmCol(r0Peak) || "" : "";
  rTxt("r0Rpm", zRpmTxt(rpm)); rE("r0Rpm").el.style.fill = ok ? rRpmCol(rpm) : "";
  rTxt("r0Stat", ok ? "ONLINE" : "ECU OFFLINE"); rE("r0Stat").el.style.fill = ok ? "#2cf564" : "";
  const m = S.st && S.st.up != null ? Math.floor(S.st.up / 60) : 0, p2 = n => String(n).padStart(2, "0");
  rTxt("r0Up", p2(Math.floor(m / 60) % 100) + ":" + p2(m % 60));
  rTxt("r0Spd", sp != null ? String(Math.round(sp)) : "--");
  rTxt("r0Af", ok && L.af > 1 ? fx(L.af, 1) : "--"); rE("r0Af").el.style.fill = ok ? rAfrCol(L.af) : "";
  rTxt("r0Ect", ok ? String(Math.round(ect)) : "--"); rE("r0Ect").el.style.fill = hot ? "#ff2a3a" : ""; rE("r0CEct").el.style.stroke = hot ? "#ff2a3a" : "";
  rTxt("r0Tps", ok ? String(Math.round(tpsShown(L))) : "--");
  rTxt("r0Bat", ok ? fx(L.bat, 1) : "--");
  rTxt("r0Inj", ok ? rInj(L.inj) : "--");
  rTxt("r0Ign", ok ? fx(L.spk, 1) : "--"); rE("r0Ign").el.style.fill = ok && L.bn ? "#ff2a3a" : "";
  rTxt("r0Map", ok && isNum(L.map) ? String(Math.round(L.map)) : "--");
  rTxt("r0Mode", ok && L.md != null ? String(L.md) : "--"); rE("r0Mode").el.style.fill = ok && L.bn ? "#ff2a3a" : "";
}

/* ---------- R1 : เกจกลม ---------- */
const R1C = { cx: 160, cy: 120, R: 112 };
const r1Ang = v => 135 + 270 * clamp(v, 0, 11000) / 11000;
function buildR1() {
  const { cx, cy, R } = R1C;
  let s = '<defs>' + RCHECK + '</defs>';
  s += '<circle cx="' + cx + '" cy="' + cy + '" r="' + R + '" class="r1Ring"/>';
  s += '<path d="' + rArc(cx, cy, R - 3.5, r1Ang(R_RED), r1Ang(11000)) + '" fill="none" stroke="#e8192c" stroke-width="5.5"/>';
  for (let v = 0; v <= 11000; v += 250) {
    const maj = v % 1000 === 0, a = r1Ang(v), p0 = rPt(cx, cy, maj ? R * 0.80 : R * 0.865, a), p1 = rPt(cx, cy, R * 0.935, a);
    s += '<line x1="' + r1f(p0[0]) + '" y1="' + r1f(p0[1]) + '" x2="' + r1f(p1[0]) + '" y2="' + r1f(p1[1]) + '" stroke="#16161a" stroke-width="' + (maj ? 2.3 : 0.9) + '"/>';
    if (maj) { const q = rPt(cx, cy, R * 0.705, a); s += '<text x="' + r1f(q[0]) + '" y="' + r1f(q[1] + 3.4) + '" class="rn r1Num" text-anchor="middle" font-size="10">' + (v / 1000) + '</text>'; }
  }
  s += '<circle cx="' + cx + '" cy="' + cy + '" r="' + (R * 0.60).toFixed(1) + '" class="r1In"/>';
  s += '<g id="r1Needle"><polygon points="' + (R * 0.58) + ',-3.4 ' + (R * 0.95) + ',-0.9 ' + (R * 0.95) + ',0.9 ' + (R * 0.58) + ',3.4" fill="#e8192c"/></g>';
  s += '<text id="r1Spd" x="160" y="106" class="rn rTx" text-anchor="middle" font-size="34">--</text>';
  s += '<text x="160" y="122" class="rt rTx2" text-anchor="middle" font-size="9">km/h</text>';
  s += '<rect x="132" y="128" width="56" height="1.4" class="rTxF"/>';
  s += '<text id="r1Rpm" x="160" y="148" class="rn rTx" text-anchor="middle" font-size="19">0</text>';
  s += '<text x="160" y="160" class="rt rTx2" text-anchor="middle" font-size="9">RPM</text>';
  s += '<text x="160" y="206" class="rt rTx2" text-anchor="middle" font-size="7.5">RPM MAX</text><text id="r1Peak" x="160" y="222" class="rn rTx" text-anchor="middle" font-size="14">0</text>';
  const col = (x, rows) => rows.map((r, i) => {
    const y = [26, 102, 178][i)NATHTML"
R"NATHTML(];
    return '<text x="' + x + '" y="' + y + '" class="rt rLbl" text-anchor="middle" font-size="9.5">' + r[0] + '</text><text id="' + r[1] + '" x="' + x + '" y="' + (y + 31) + '" class="rn rTx" text-anchor="middle" font-size="17">--</text><rect x="' + (x - 22) + '" y="' + (y + 43) + '" width="44" height="1" class="rLine"/>';
  }).join("");
  s += col(25, [["TPS %", "r1Tps"], ["AFR", "r1Afr"], ["ECT °C", "r1Ect"]]) + col(296, [["INJ ms", "r1Inj"], ["IGN °", "r1Ign"], ["BAT V", "r1Bat"]]);
  return s;
}
function renderR1(L) {
  const ok = !!L, rpm = ok ? L.rpm : 0, sp = rSpeed(L);
  rAttr("r1Needle", "transform", "translate(160 120) rotate(" + r1Ang(rpm).toFixed(1) + ")");
  rTxt("r1Spd", sp != null ? String(Math.round(sp)) : "--");
  rTxt("r1Rpm", zRpmTxt(rpm));
  rE("r1Rpm").el.style.fill = ok ? rRpmCol(rpm) : "";
  if (rpm > r1Peak) r1Peak = rpm;
  rTxt("r1Peak", zRpmTxt(r1Peak)); rE("r1Peak").el.style.fill = r1Peak >= R_RED ? "#ff2a3a" : "";
  const hot = rEctHot(L), ect = ok ? (isNum(L.ect) ? L.ect : L.eot) : null;
  rTxt("r1Tps", ok ? String(Math.round(tpsShown(L))) : "--");
  rTxt("r1Afr", ok && L.af > 1 ? fx(L.af, 1) : "--"); rE("r1Afr").el.style.fill = ok ? rAfrCol(L.af) : "";
  rTxt("r1Ect", ok ? String(Math.round(ect)) : "--"); rE("r1Ect").el.style.fill = hot ? "#ff2a3a" : "";
  rTxt("r1Inj", ok ? rInj(L.inj) : "--");
  rTxt("r1Ign", ok ? fx(L.spk, 1) : "--");
  rTxt("r1Bat", ok ? fx(L.bat, 1) : "--");
}

/* ---------- R2 (รหัส r1p) : การ์ดซ้าย + หน้าปัดรอบ 44 ช่อง + TPS (พิกัดตาม tools/build_sg_page.py) ---------- */
const G2 = { cx: 225, cy: 96, k: 0.93 };
const g2P = (r, a) => rPt(G2.cx, G2.cy, G2.k * r, a).map(r1f).join(" ");
const g2T = (x, y, s, size, cls, al, id) => '<text ' + (id ? 'id="' + id + '" ' : "") + 'x="' + r1f(x) + '" y="' + r1f(y) + '" class="rn g2I ' + cls + '" font-size="' + size + '" text-anchor="' + (al || "start") + '">' + s + "</text>";
function buildR1p() {
  const k = G2.k, card = pts => '<polygon points="' + pts + '" class="g2Card"/>';
  const icons = ["M7 13V3a2 2 0 014 0v10a4 4 0 11-4 0zM9 7v9M13 4h4M13 8h3",
    "M6 1h7v3H6zM7 4v2M12 4v2M5 6h9v6l-2 2H7l-2-2zM8 14h3v3H8zM14 8h3v3h-3M7 19l-1 1.5M9.5 19v2M12 19l1 1.5",
    "M1 5h17v12H1zM4 5V2.5h3V5M12 5V2.5h3V5M4 11h4M11.5 11h4M13.5 9v4", "M6 2L1 18M12 2l5 16M9 3v3M9 9v3M9 15v3"];
  let s = "";
  [["ECT", "°C", "r1pEct", 89], ["INJ", "ms", "r1pInj", 87], ["BATT", "V", "r1pBat", 94], ["TRIP", "km", "r1pTrip", 86]].forEach((c, i) => {
    const y = 3 + i * 47;
    s += card("6," + y + " 115," + y + " 109," + (y + 43) + " 10," + (y + 43) + " 4," + (y + 37) + " 4," + (y + 6));
    s += '<path d="M5.8 ' + (y + 6) + "V" + (y + 37) + '" stroke="#ff3b1f" stroke-width="2.6"/>';
    s += '<path transform="translate(11 ' + (y + 16) + ') scale(1.05)" d="' + icons[i] + '" fill="none" stroke="#ff5a2a" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"/>';
    s += g2T(37, y + 16, c[0], 13, "g2L") + g2T(105, y + 38, c[1], 12, "g2L", "end") + g2T(c[3], y + 38, "--", 25, "rTx", "end", c[2]);
  });
  s += card("6,191 115,191 127,237 8,237 4,231 4,197") + g2T(12, 211, "A/F", 15, "rTx") + g2T(80, 211, "--", 17, "rTx", "end", "r1pAfr") + g2T(117, 210, "", 10.5, "", "end", "r1pWord");
  ["#1f7dff", "#12c4c0", "#2fd45a", "#9fe02f", "#ffa21a", "#ff3b1f"].forEach((c, i) => s += '<rect x="' + (11 + i * 18) + '" y="219" width="17" height="11" fill="' + c + '"/>');
  s += '<rect id="r1pPtr" x="9" y="216" width="4" height="16" class="rTxF" stroke="var(--rin)"/>';
  s += '<circle cx="' + G2.cx + '" cy="' + G2.cy + '" r="' + 100 * k + '" class="g2Face" stroke-width="' + 3.2 * k + '"/>';
  for (let i = 0; i < 44; i++) {
    const b = 130 + 280 * i / 44 + 0.7, e = 130 + 280 * (i + 1) / 44 - 0.7;
    s += '<path id="r1pS' + i + '" d="M' + g2P(96, b) + "L" + g2P(96, e) + "L" + g2P(83, e) + "L" + g2P(83, b) + 'Z"/>';
  }
  s += '<path d="' + rArc(G2.cx, G2.cy, 80 * k, 130, 410) + '" fill="none" stroke="#ff4a1f" stroke-width="1"/>';
  for (let n = 0; n < 12; n++) { const a = 130 + 280 * n / 11, q = rPt(G2.cx, G2.cy, 69 * k, a); s += g2T(q[0], q[1] + 4.5, n, 12.5, n >= 9 ? "g2Red" : "rTx", "middle"); }
  s += '<circle cx="' + G2.cx + '" cy="' + G2.cy + '" r="' + 55 * k + '" class="g2Face" stroke-width="1"/>';
  s += g2T(225, 68, "RPM", 10, "g2Red", "middle") + g2T(225, 83, "0", 19, "rTx", "middle", "r1pRpm") + g2T(223, 123, "--", 48, "rTx", "middle", "r1pSpd") + g2T(225, 135, "km/h", 10, "rTx", "middle");
  s += g2T(225, 163, "RPM MAX", 9.5, "g2Red", "middle") + g2T(225, 180, "--", 19, "rTx", "middle", "r1pPk");
  s += card("166,194 289,194 283,237 170,237 164,231 164,200") + g2T(175, 221, "TPS", 16, "g2L") + g2T(262, 228, "--", 30, "rTx", "end", "r1pTps") + g2T(275, 228, "%", 13, "g2L", "end");
  s += '<rect id="r1pTripHit" x="4" y="144" width="111" height="43" fill="transparent"/><circle id="r1pDialHit" cx="225" cy="96" r="93" fill="transparent"/>';
  return s;
}
function renderR1p(L) {
  const ok = !!L, rpm = ok ? L.rpm : 0, sp = rSpeed(L), af = ok && L.af > 1 ? L.af : 0;
  if (L) pkTick(L);
  const lit = Math.min(44, Math.max(0, Math.ceil(rpm / 250))), pk = PK.rpm > 0 ? Math.min(44, Math.ceil(PK.rpm / 250)) - 1 : -1;
  for (let i = 0; i < 44; i++) {
    const v = i * 11 / 44, red = v >= 8.5;
    rAttr("r1pS" + i, "fill", i < lit ? (red ? "#ff2a1a" : v < 4.7 ? "#ffd42a" : v < 7 ? "#ffaa1c" : "#ff7a14") : i === pk ? "var(--rtx)" : red ? "var(--g2offr)" : "var(--g2off)");
  }
  rTxt("r1pRpm", zRpmTxt(rpm)); rE("r1pRpm").el.style.fill = ok ? rRpmCol(rpm) : "";
  rTxt("r1pSpd", sp != null ? String(Math.round(sp)) : "--");
  rTxt("r1pPk", PK.rpm > 0 ? zRpmTxt(PK.rpm) : "--");
  const hot = rEctHot(L), ect = ok ? (isNum(L.ect) ? L.ect : L.eot) : null, trip = ok && isNum(L.trip) ? L.trip : null;
  rTxt("r1pEct", ok ? String(Math.round(ect)) : "--"); rE("r1pEct").el.style.fill = hot ? "#ff2a3a" : "";
  rTxt("r1pInj", ok ? rInj(L.inj) : "--");
  rTxt("r1pBat", ok ? fx(L.bat, 1) : "--");
  rTxt("r1pTrip", trip == null ? "--" : trip < 100 ? fx(trip, 1) : String(Math.round(trip)));
  rTxt("r1pTps", ok ? String(Math.round(tpsShown(L))) : "--");
  rTxt("r1pAfr", af ? fx(af, 1) : "--");
  const w = !af ? -1 : af < 12.5 ? 0 : af <= 16 ? 1 : 2;
  rTxt("r1pWord", w < 0 ? "" : ["RICH", "IDEAL", "LEAN"][w]); rE("r1pWord").el.style.fill = w < 0 ? "" : ["#1fa0ff", "#22b04a", "#ff5028"][w];
  const a = clamp(af || 10, 10, 20), x = a < 12.5 ? 11 + (a - 10) * 36 / 2.5 : a <= 16 ? 47 + (a - 12.5) * 36 / 3.5 : 83 + (a - 16) * 35 / 4;
  rAttr("r1pPtr", "x", r1f(x - 2));
}

/* ---------- R3 (รหัส r3) : A/F ครึ่งวง ---------- */
const R3C = { cx: 143.97, cy: 157.02 };                                                                                                    // = จุดกลางของเกจ (159.97 , 174.47) x 0.9
const R3Z = [[180, 227.4, "#ff1a26", T("หนา")], [227.4, 260.5, "#ffa30d", T("กำลังดี")], [260.5, 309.2, "#18d84a", T("สมบูรณ์ / เหมาะสม")], [309.2, 360, "#2b8cf0", T("บาง")]];   // มุมบนจอ
const R3MAP = [[10, 180], [12.5, 132.6], [13, 99.5], [16, 50.8], [20, 0]];                                                                                                // A/F -> มุมครึ่งวง (180 = ซ้าย , 0 = ขวา)
function r3Deg(af) {
  const a = clamp(af, 10, 20);
  for (let i = 1; i < R3MAP.length; i++) if (a <= R3MAP[i][0]) { const A = R3MAP[i - 1], B = R3MAP[i], t = (a - A[0]) / (B[0] - A[0]); return A[1] + (B[1] - A[1]) * t; }
  return 0;
}
function buildR3() {
  const { cx, cy } = R3C, g = 0.9;
  let s = '<defs>' + RCHECK + '<filter id="r3glow" filterUnits="userSpaceOnUse" x="0" y="0" width="288" height="216"><feGaussianBlur stdDeviation="2.2" result="b"/><feMerge><feMergeNode in="b"/><feMergeNode in="SourceGraphic"/></feMerge></filter></defs>';
  s += '<rect width="288" height="23" class="r2Top"/>';
  s += '<g class="rIco" transform="translate(126 5)" fill="none" stroke-width="1.5"><rect x="0" y="3" width="16" height="9" rx="2"/><path d="M4 1.4v1.6M12 1.4v1.6M4 7.5h3M10 7.5h3M11.5 6v3"/></g>';
  s += '<text id="r3)NATHTML"
R"NATHTML(Bat" x="146" y="17" class="rt rTx" font-size="13">-- V</text>';
  s += '<g class="rIco" transform="translate(196 3)" fill="none" stroke-width="1.5"><path d="M5 13V3a1.8 1.8 0 013.6 0v10a3.6 3.6 0 11-3.6 0z"/><path d="M11 4h3M11 7h2"/></g>';
  s += '<text id="r3Ect" x="216" y="17" class="rt rTx" font-size="13" text-anchor="start">-- °C</text>';
  R3Z.forEach(z => {
    s += '<path d="' + rRing(cx, cy, 86, 111, z[0] + g, z[1] - g) + '" fill="' + z[2] + '"/>';
    s += '<path d="' + rArc(cx, cy, 113.6, z[0] + g, z[1] - g) + '" stroke="' + z[2] + '" stroke-width="1.4" fill="none"/>';
    const mid = (z[0] + z[1]) / 2, th = 360 - mid, p = rPt(cx, cy, 98.5, mid);
    s += '<text transform="translate(' + r1f(p[0]) + " " + r1f(p[1]) + ") rotate(" + (90 - th).toFixed(1) + ')" text-anchor="middle" dy="3" font-size="' + (z[3].length > 8 ? 8.2 : 10.5) + '" font-weight="800" fill="#000" fill-opacity=".42">' + z[3] + '</text>';
  });
  [[10, "10.0"], [12, "12.0"], [12.5, "12.5"], [13, "13.0"], [14.7, "14.7"], [16, "16.0"], [18, "18.0"], [20, "20.0"]].forEach(l => {
    const m = r3Deg(l[0]), p = rPt(cx, cy, 124, 360 - m), end = l[0] === 10 || l[0] === 20;
    s += '<text x="' + r1f(end ? (l[0] === 10 ? cx - 113 : cx + 113) : p[0]) + '" y="' + r1f(end ? cy + 12 : p[1] + 3.4) + '" class="rt rTx" text-anchor="middle" font-size="9.5">' + l[1] + '</text>';
  });
  s += '<g id="r3Ptr" style="display:none" transform="rotate(270 ' + cx + " " + cy + ')"><line x1="' + (cx + 86.1) + '" y1="' + cy + '" x2="' + (cx + 111.5) + '" y2="' + cy + '" class="r3PtrO" stroke-width="5.4" stroke-linecap="round"/><line x1="' + (cx + 86.1) + '" y1="' + cy + '" x2="' + (cx + 111.5) + '" y2="' + cy + '" class="r3PtrI" stroke-width="3.1" stroke-linecap="round" filter="url(#r3glow)"/></g>';
  s += '<text id="r3Af" x="144" y="147" class="rt rTx" text-anchor="middle" font-size="62">--</text>';
  s += T('<text x="144" y="166" class="rt rTx2" text-anchor="middle" font-size="12.5">อัตราส่วน A/F</text>');
  const card = (x, w, th, en, id, unit) =>
    '<rect x="' + x + '" y="174" width="' + w + '" height="35" rx="6" class="rCard"/><text x="' + (x + 7) + '" y="186" class="rt rTx2" font-size="8">' + th + '</text><text x="' + (x + w - 7) + '" y="186" class="rt rTx2" text-anchor="end" font-size="7">' + en + '</text>' +
    '<text id="' + id + '" x="' + (x + 7) + '" y="204" class="rt rTx" font-size="19">--</text>' + (unit ? '<text id="' + id + 'U" x="' + (x + 56) + '" y="204" class="rt rTx2" font-size="9">' + unit + '</text>' : "");
  s += card(7, 88, T("องศาลิ้นเร่ง"), "TPS", "r3Tps") + card(100, 88, T("รอบเครื่องยนต์"), "RPM", "r3Rpm") + card(192.5, 88, T("ค่าหัวฉีด"), "INJECTOR", "r3Inj", "ms");
  return s;
}
function renderR3(L) {
  const ok = !!L, af = ok ? L.af : 0, has = ok && af > 1, now = new Date();
  const ptr = rE("r3Ptr").el;
  if (ptr) { const d = has ? "" : "none"; if (ptr.style.display !== d) ptr.style.display = d; if (has) rAttr("r3Ptr", "transform", "rotate(" + (360 - r3Deg(af)).toFixed(1) + " " + R3C.cx + " " + R3C.cy + ")"); }
  rTxt("r3Af", has ? fx(af, 1) : "--");
  rTxt("r3Bat", ok ? fx(L.bat, 1) + " V" : "-- V");
  const ect = ok ? (isNum(L.ect) ? L.ect : L.eot) : null, hot = rEctHot(L);
  rTxt("r3Ect", ok ? Math.round(ect) + " °C" : "-- °C"); rE("r3Ect").el.style.fill = hot ? "#ff2a3a" : "";
  rTxt("r3Tps", ok ? Math.round(tpsShown(L)) + "%" : "--");
  rTxt("r3Rpm", ok ? zRpmTxt(L.rpm) : "--"); rE("r3Rpm").el.style.fill = ok ? rRpmCol(L.rpm) : "";
  rTxt("r3Inj", ok ? rInj(L.inj) : "--");
}

/* ---------- R4 (รหัส r4) : DRAG จับเวลาแข่ง (ตรรกะจับเวลาอยู่ที่เกจ แอปแสดงผล + สั่ง ARM) ---------- */
const R4_STAT = [[T("รอสัญญาณ GPS…"), "#ffae05"], [T("แตะ = ARM พร้อมออกตัว"), ""], [T("พร้อม · ออกตัวได้เลย"), "#2cf58a"], [T("กำลังวิ่ง"), "#ff4646"], [T("จบรอบ · แตะ = รอบใหม่"), "#2cf58a"]];
function buildR4() {
  let s = '<rect width="320" height="24" class="r2Top"/>';
  s += '<text x="8" y="18" class="rt rLbl" font-size="15">DRAG</text><text id="r4Stat" x="147" y="17" class="rt rTx" text-anchor="middle" font-size="12.5">--</text>';
  s += '<text x="246" y="18" class="rt rTx2" font-size="10">GPS</text><circle id="r4Dot" cx="240" cy="12" r="4" fill="#ff3c3c"/><text id="r4Sat" x="312" y="18" class="rt rTx2" text-anchor="end" font-size="11">--</text>';
  s += '<rect x="6" y="28" width="308" height="94" rx="14" class="rCard"/><rect x="122" y="36" width="1" height="78" class="rLine"/>';
  s += '<text x="14" y="43" class="rt rLbl" font-size="9.5">SPEED</text><text x="52" y="43" class="rt rTx2" font-size="9.5">km/h</text><text x="132" y="43" class="rt rLbl" font-size="9.5">TIME</text><text x="160" y="43" class="rt rTx2" font-size="9.5">s</text>';
  s += '<text id="r4Spd" x="114" y="98" class="rt rTx" text-anchor="end" font-size="45">--</text><text id="r4Time" x="308" y="98" class="rt rTx" text-anchor="end" font-size="60">0.00</text>';
  s += '<text x="14" y="117" class="rt rTx2" font-size="8.5">MAX</text><text id="r4Max" x="64" y="117" class="rt rLbl" text-anchor="end" font-size="12">--</text><text x="67" y="117" class="rt rTx2" font-size="8.5">km/h</text>';
  s += '<text x="132" y="117" class="rt rTx2" font-size="8.5">BEST</text><text id="r4Best" x="288" y="117" class="rt rTx" text-anchor="end" font-size="12">--.--</text><text x="293" y="117" class="rt rTx2" font-size="8.5">s</text>';
  s += '<rect x="6" y="126" width="308" height="36" rx="10" class="rCard"/>';
  s += T('<text id="r4Lb" x="12" y="146" class="rt rLbl" font-size="12">ระยะ</text><text id="r4Dist" x="138" y="151" class="rt rTx" text-anchor="end" font-size="17">0</text><text id="r4Un" x="142" y="146" class="rt rTx2" font-size="12">m</text>');
  s += '<rect x="198" y="138" width="108" height="10" rx="5" class="rLine" opacity=".35"/><rect id="r4Bar" x="198" y="138" width="0" height="10" rx="5" fill="#2da0ff"/><rect x="251.4" y="135" width="1.2" height="16" class="rTx2"/>';
  s += '<text x="198" y="159" class="rt rTx2" font-size="7">0</text><text x="252" y="159" class="rt rTx2" text-anchor="middle" font-size="7">201</text><text x="306" y="159" class="rt rTx2" text-anchor="end" font-size="7">402 m</text>';
  [[6, "0-60", "km/h"], [68, "0-100", "km/h"], [130, "201 m", "1/8 mile"], [192, "402 m", "1/4 mile"], [254, "1000 m", "1 km"]].forEach((c, i) => {
    s += '<rect x="' + c[0] + '" y="166" width="60" height="70" rx="10" class="rCard"/><text x="' + (c[0] + 6) + '" y="181" class="rt rLbl" font-size="11">' + c[1] + '</text>';
    s += '<text id="r4S' + i + '" x="' + (c[0] + 6) + '" y="209" class="rt rTx" font-size="15">--.--</text><text x="' + (c[0] + 52) + '" y="209" class="rt rTx2" font-size="9">s</text><text x="' + (c[0] + 6) + '" y="229" class="rt rTx2" font-size="8.5">' + c[2] + '</text>';
  });
  s += '<rect x="0" y="0" width="320" height="240" fill="transparent" id="r4Hit"/>';
  return s;
}
function renderR4(L) {
  const dg = L && L.dg, btn = $("#rDg");
  const st = dg ? dg[0] : 0, gps = dg ? dg[1] === 1 : false, el = dg ? dg[2] : 0, dist = dg ? dg[3] : 0, res = dg ? dg.slice(4, 8).concat(dg.length > 10 ? dg[10] : -1) : [-1, -1, -1, -1, -1], trap = dg ? dg[8] : -1, best = dg ? dg[9] : -1;
  const sidx = (st === 0 && !gps) ? 0 : st + 1, sp = rSpeed(L), grn = "#18c45a";
  const stat = dg ? R4_STAT[sidx] : [T("ต้องอัปเดตเฟิร์มแวร์เกจ"), "#ffae05"];
  const dl = S.st && Array.isArray(S.st.dl) ? S.st.dl.length : -1;              // ข้อความบันทึกรอบ เหมือนแผ่นป้ายบนเกจ
  let txt = stat[0], col = stat[1];
  if (dl >= 0 && st === 1) txt = dl >= 5 ? T("พร้อม · ทับรอบเก่าสุด") : T("พร้อม · รอบที่ ") + (dl + 1) + "/5";
  if (dl > 0 && st === 3 && dg[11] === 1) txt = T("บันทึกแล้ว ") + dl + "/5";
  rTxt("r4Stat", txt); rE("r4Stat").el.style.fill = col;
  rAttr("r4Dot", "fill", gps ? "#2cf564" : (S.link === "on" ? "#ffae05" : "#ff3c3c"));
  rTxt("r4Sat", S.st && S.st.gsat != null && S.st.gok ? String(S.st.gsat) : "--");
  rTxt("r4Spd", sp != null ? String(Math.round(sp)) : "--");
  rTxt("r4Max", PK.spd >= 0.5 ? String(Math.round(PK.spd))NATHTML"
R"NATHTML() : "--");     // MAX ความเร็วของเกจ (g_dgMax)
  rTxt("r4Time", (el >= 100 ? el.toFixed(0) : el.toFixed(2))); rE("r4Time").el.style.fill = st === 3 && res[3] >= 0 ? grn : (st === 0 || st === 1 ? "var(--rtx2)" : "");
  const f2 = v => v >= 100 ? v.toFixed(0) : v >= 0 ? v.toFixed(2) : "--.--";               // เหมือน dgNum ของเกจ : >= 100 วินาทีไม่มีทศนิยม
  rTxt("r4Best", f2(best));
  const done = st === 3 && trap > 0;
  rTxt("r4Lb", done ? T("ท้ายระยะ") : T("ระยะ")); rTxt("r4Dist", String(Math.round(done ? trap : dist))); rTxt("r4Un", done ? "km/h" : "m");
  for (let i = 0; i < 5; i++) { rTxt("r4S" + i, f2(res[i])); rE("r4S" + i).el.style.fill = res[i] >= 0 ? grn : "var(--rtx2)"; }
  const fr = Math.min(1, Math.max(0, (st === 3 && res[3] >= 0 ? 402.336 : dist) / 402.336));
  rAttr("r4Bar", "width", (108 * fr).toFixed(1)); rAttr("r4Bar", "fill", st === 3 && res[3] >= 0 ? grn : "#2da0ff");
  if (btn) { btn.textContent = st === 0 ? "ARM" : st === 3 ? T("ล้างผล") : T("ยกเลิก"); btn.disabled = !dg || (st === 0 && !gps); btn.classList.toggle("grn", st === 0 || st === 1); btn.classList.toggle("red", st === 2); }
}

/* ---------- ควบคุมแท็บ / วาดหน้า ---------- */
function rBuild(t) {
  if (RP.built[t]) return;
  const svg = document.getElementById("rSvg-" + t); if (!svg) return;
  svg.innerHTML = t === "r0" ? buildR0() : t === "r1" ? buildR1() : t === "r1p" ? buildR1p() : t === "r3" ? buildR3() : t === "r4" ? buildR4() : buildZ(t);
  RP.built[t] = true;
}
function setRTab(t) {
  if (!RTABS.includes(t)) t = "r1";
  if (t === "r1" && RP.tab !== "r1") { const L0 = live(); r1Peak = L0 ? L0.rpm : 0; }   // เกจรีเซ็ตรอบพีคตอนเข้าหน้า R1
  RP.tab = t; LS.set("nat.rtab", t); rBuild(t);
  $$("#rSide .sb").forEach(b => b.classList.toggle("on", b.dataset.r === t));
  $$(".rsvg").forEach(v => v.classList.toggle("on", v.id === "rSvg-" + t));
  $("#rDg").classList.toggle("hide", t !== "r4");
  S.dirty = true;
}
function renderRpages() {
  const L = live();
  if (RP.tab === "r0") renderR0(L);
  else if (RP.tab === "r1") renderR1(L); else if (RP.tab === "r1p") renderR1p(L); else if (RP.tab === "r3") renderR3(L); else if (RP.tab === "r4") renderR4(S.live && nowMs() - S.liveT < 2500 ? S.live : null); else renderZ(RP.tab, L);
}
function initRpages() {
  $$("#rSide .sb").forEach(b => b.onclick = () => setRTab(b.dataset.r));
  $("#rSvg-r1p").addEventListener("click", e => {
    if (e.target.closest("#r1pTripHit")) { if (S.link === "on") send("C p"); toast(T("รีเซ็ตทริปแล้ว")); }
    else if (e.target.closest("#r1pDialHit")) { PK.rpm = 0; if (S.link === "on") send("C q"); S.dirty = true; toast(T("รีเซ็ต RPM MAX แล้ว")); }
  });
  $("#rGo").onclick = () => { if (S.link !== "on") return toast(T("ยังไม่ได้เชื่อมต่อเกจ")); send("G " + R_GAUGE_PAGE[RP.tab]); toast(T("สั่งเกจเด้งไปหน้า ") + ((RNAME[RP.tab]) || RP.tab.toUpperCase())); };
  $("#rDg").onclick = () => { if (S.link !== "on") return toast(T("ยังไม่ได้เชื่อมต่อเกจ")); send("D"); };
  setRTab(QS.get("r") || LS.get("nat.rtab") || "r1");
}

/* ============================================================
   หน้า R5–R12 ของเกจ (ในโค้ดเฟิร์มแวร์ = R5–R12 , gauge_pages6.inc) — วาดตามพิกัดเดียวกับที่เกจ (ผืนผ้าใบ 1280x960 หน่วยออกแบบ)
   รหัสภายในใช้ชื่อตามโค้ดเฟิร์มแวร์ r5..r12 ; ชื่อที่เห็น R5..R12 ; เลขหน้าเกจ (คำสั่ง G) : r5=10 r6=11 r7=12 r8=13 r9=14 r10=15 r11=16 r12=22
   ค่า : รอบ/TPS/AFR/ECT/IAT/MAP/BAT/หัวฉีด/จุดระเบิด/STFT/O2 จากค่าสดของเกจ ; ความเร็วจาก GPS (rSpeed) ; ค่าพีคนับในแอป (แตะหน้า T("ค่า MAX") = รีเซ็ต)
   ============================================================ */
const ZP = [["r5", "R5", T("ปัดความเร็ว"), 10], ["r6", "R6", T("RPM ใหญ่"), 11], ["r7", "R7", T("วง AFR/RPM"), 12], ["r8", "R8", T("ความเร็วยักษ์"), 13],
  ["r9", "R9", T("เกจครึ่งวง"), 14], ["r10", "R10", T("วงแหวน 3 วง"), 15], ["r11", "R11", T("ค่า MAX"), 16], ["r12", "R12", T("ข้อมูลรวม"), 22]];
const ZC = { BL: "#2f8cff", GR: "#32c85a", YL: "#ffc41e", OR: "#ff821e", RD: "#e8182a" };
const RPM_MAXZ = 11000;

/* ---------- ค่าพีค (นับในแอป) ---------- */
const PK = { rpm: 0, spd: 0, ect: 0, map: 0, ign: -99, bat: 99 };
/* ความเร็วสูงสุด (MAX) : จำข้ามการปิด-เปิดแอป (localStorage) ; รีเซ็ตเองด้วยการแตะที่ป้าย MAX */
let pkSpdSaved = 0;
function pkSpdStore(v) { try { v = Math.round(v); if (v !== pkSpdSaved) { localStorage.setItem("mxSpd", String(v)); pkSpdSaved = v; } } catch (e) {} }
try { const v = Number(localStorage.getItem("mxSpd")); if (v > 0 && v < 1000) { PK.spd = v; pkSpdSaved = v; } } catch (e) {}
function pkResetSpd() { PK.spd = 0; pkSpdStore(0); if (S.link === "on") send("C x"); S.dirty = true; }
function pkReset() { PK.rpm = 0; PK.ect = 0; PK.map = 0; PK.ign = -99; PK.bat = 99; pkResetSpd(); if (S.link === "on") send("C k"); S.dirty = true; }
function pkTick(L) {
  if (!L || !(L.s === 2 || L.s === 3)) return;
  if (Array.isArray(L.pk) && L.pk.length >= 6) {                          // เกจส่งค่าพีคมาเอง (นับตั้งแต่เปิดเครื่อง ; ความเร็วสูงสุดจำในแฟลช) -> ใช้ตรงกับหน้าเกจ
    PK.rpm = L.pk[0]; PK.spd = L.pk[1]; PK.ect = L.pk[2]; PK.map = L.pk[3]; PK.ign = L.pk[4]; PK.bat = L.pk[5]; return;
  }
  if (L.rpm > PK.rpm) PK.rpm = L.rpm;
  const sp = rSpeed(L); if (sp != null && sp > PK.spd) { PK.spd = sp; pkSpdStore(sp); }
  const e = isNum(L.ect) ? L.ect : L.eot; if (e > PK.ect) PK.ect = e;
  if (isNum(L.map) && L.map > PK.map) PK.map = L.map;
  if (L.spk > PK.ign) PK.ign = L.spk;
  if (L.bat > 5 && L.bat < PK.bat) PK.bat = L.bat;
}

/* ---------- ตัวช่วยวาด (หน่วยออกแบบ) ---------- */
const zDeg = (s) => s.replace(/\^/g, "°");
const zPt = (cx, cy, r, t) => { const a = t * Math.PI / 180; return [cx + r * Math.sin(a), cy - r * Math.cos(a)]; };   // มุมตามเข็มจากบน
const zf = n => n.toFixed(1);
function zArcD(cx, cy, r, t0, t1) {
  if (t1 - t0 < 0.05) return "";
  const p = zPt(cx, cy, r, t0), q = zPt(cx, cy, r, t1);
  return "M" + zf(p[0]) + " " + zf(p[1]) + "A" + r + " " + r + " 0 " + (t1 - t0 > 180 ? 1 : 0) + " 1 " + zf(q[0]) + " " + zf(q[1]);
}
function zArcEl(id, cx, cy, r0, r1, t0, t1, col, cls) {
  return '<path' + (id ? ' id="' + id + '"' : "") + ' d="' + zArcD(cx, cy, (r0 + r1) / 2, t0, t1) + '" fill="none" stroke-width="' + (r1 - r0) + '"' + (cls ? ' class="' + cls + '"' : ' stroke="' + col + '"') + "/>";
}
const zCap = em => em <= 38 ? 24 : em <= 48 ? 30 : 36;                      // ความสูงตัวพิมพ์ใหญ่ของฟอนต์ป้าย (หน่วยออกแบบ)
function zLabel(s, x, ymid, em, cls, al) {                                   // al 0 ซ้าย 1 กลาง 2 ขวา
  return '<text x="' + x + '" y="' + zf(ymid + zCap(em) / 2) + '" font-size="' + em + '" class="zl ' + cls + '" text-anchor="' + ["start", "middle", "end"][al || 0] + '">' + zDeg(s) + "</text>";
}
function zNum(id, name, x, ymid, al, txt, up) {                              // name = ความสูงตัวเลข (px จอ) ตามชื่อฟอนต์ ZIxx / ZUxx
  const cap = name * 4;
  return '<text id="' + id + '" x="' + x + '" y="' + zf(ymid + cap / 2) + '" font-size="' + zf(cap / 0.72) + '" class="' + (up ? "zu" : "zn") + '" text-anchor="' + ["start", "middle", "end"][al] + '">' + (txt || "--") + "</text>";
}
function zNumL(id, name, x, ymid, al, txt) {                                 // ตัวเลขชนิดป้าย (MAX xxx) : ZL6 / ZL7 / ZL9
  const cap = { 6: 24, 7: 30, 9: 36 }[name];
  return '<text id="' + id + '" x="' + x + '" y="' + zf(ymid + cap / 2) + '" font-size="' + zf(cap / 0.7) + '" class="zl zlab" text-anchor="' + ["start", "middle", "end"][al] + '">' + (txt || "MAX --") + "</text>";
}
const zRule = (x0, x1, y) => '<line x1="' + x0 + '" y1="' + y + '" x2="' + x1 + '" y2="' + y + '" class="zrule" stroke-width="4"/>';
const zCard = (x, y, w, h) => '<rect x="' + x + '" y="' + y + '" width="' + w + '" height="' + h + '" rx="28" class="zcard"/>';
const zRpmCol = r => r < 5000 ? ZC.BL : r < 7000 ? ZC.GR : r < 8000 ? ZC.YL : r < R_RED ? ZC.OR : ZC.RD;
const zAfrCol = a => a < 1 ? "var(--ztrack)" : a < 12.5 ? ZC.RD : a < 13.5 ? ZC.YL : a <= 15.5 ? ZC.GR : ZC.BL;
const zAfrFrac = a => clamp((a - 10) / 9, 0, 1);
function zDim(hex) {        )NATHTML"
R"NATHTML(                                                 // สีช่องที่ยังไม่ติด (เหมือน zDimC ของเกจ)
  const n = parseInt(hex.slice(1), 16), c = [n >> 16 & 255, n >> 8 & 255, n & 255];
  const bg = cfg.day ? [235, 238, 244] : [0, 0, 0], k = 26 / 32;
  return "rgb(" + c.map((v, i) => Math.round(v + (bg[i] - v) * k)).join(",") + ")";
}
const zAttr = (id, a, v) => rAttr(id, a, v);
function zFill(id, col) { const e = rE(id); if (e.el && e.fc !== col) { e.el.style.fill = col; e.fc = col; } }
function zStroke(id, col) { const e = rE(id); if (e.el && e.sc !== col) { e.el.style.stroke = col; e.sc = col; } }
const zRpmTxt = v => { const r = (Math.round(v) + 5) / 10 | 0; const x = r * 10; return x >= 1000 ? Math.floor(x / 1000) + "," + ("00" + (x % 1000)).slice(-3) : String(x); };
const zMaxSpd = () => PK.spd >= 0.5 ? "MAX " + Math.round(PK.spd) : "MAX --";
const zMaxRpm = () => PK.rpm > 0 ? "MAX " + zRpmTxt(PK.rpm) : "MAX --";

/* ---------- สร้างแต่ละหน้า ---------- */
function zTri(cx, cy, rt, rb, hw, th) {                                      // สามเหลี่ยมเข็ม ; th องศาตามเข็มจากบน
  const t = th * Math.PI / 180, s = Math.sin(t), c = Math.cos(t);
  return [[cx + rt * s, cy - rt * c], [cx + rb * s + hw * c, cy - rb * c + hw * s], [cx + rb * s - hw * c, cy - rb * c - hw * s]].map(p => zf(p[0]) + "," + zf(p[1])).join(" ");
}
const Z5 = { cx: 640, cy: 480, ro: 430, ri: 362.4 };
function buildZ(t) {
  const p = t + "_";
  let s = "";
  if (t === "r5") {
    s += zArcEl("", Z5.cx, Z5.cy, Z5.ri, Z5.ro, -120, 120, "", "zring") + zArcEl("", Z5.cx, Z5.cy, Z5.ri, Z5.ro, 96, 120, ZC.RD);
    s += '<circle cx="640" cy="480" r="356.5" fill="#080808"/><circle cx="640" cy="480" r="344.3" class="zin"/>';
    for (let i = 0; i <= 20; i++) {
      const th = -120 + i * 12, r0 = i % 2 === 0 ? Z5.ri : 384.2, a = zPt(Z5.cx, Z5.cy, r0, th), b = zPt(Z5.cx, Z5.cy, Z5.ro, th);
      s += '<line x1="' + zf(a[0]) + '" y1="' + zf(a[1]) + '" x2="' + zf(b[0]) + '" y2="' + zf(b[1]) + '" class="ztick" stroke-width="' + (i % 2 === 0 ? 8 : 3.6) + '"/>';
      if (i % 2 === 0) { const q = zPt(Z5.cx, Z5.cy, 316.5, th); s += zLabel(String(i * 10), zf(q[0]), q[1], 31, "ztx", 1); }
    }
    s += zLabel("km/h", 622, 589, 48, "zsub", 2) + zLabel("RPM", 622, 776, 38, "zsub", 2) + '<line x1="435" y1="631" x2="845" y2="631" class="ztx2" stroke-width="5"/>';
    ["TPS %", "AFR", "IAT ^C"].forEach((l, i) => { const y = 70 + i * 300; s += zLabel(l, 40, y + 28, 36, "zlab", 0) + zRule(30, 190, y + 205); });
    ["ECT ^C", "MAP kPa", "BAT V"].forEach((l, i) => { const y = 70 + i * 300; s += zLabel(l, 1105, y + 28, 36, "zlab", 0) + zRule(1095, 1262, y + 205); });
    s += '<polygon id="' + p + 'nd" points="' + zTri(640, 480, 425, 352, 10.8, -120) + '" fill="' + ZC.RD + '"/>';
    s += zNum(p + "spd", 44, 640, 432, 1) + zNum(p + "rpm", 14, 640, 704, 1) + zNumL(p + "ms", 7, 658, 589, 0) + zNumL(p + "mr", 7, 658, 776, 0);
    s += zNum(p + "tps", 14, 40, 198, 0) + zNum(p + "afr", 14, 40, 498, 0) + zNum(p + "iat", 14, 40, 798, 0) + zNum(p + "ect", 14, 1255, 198, 2) + zNum(p + "map", 14, 1255, 498, 2) + zNum(p + "bat", 14, 1255, 798, 2);
  } else if (t === "r6") {
    const w = (1240 - 40 - 15 * 8) / 16;
    for (let i = 0; i < 16; i++) { const xa = 40 + i * (w + 8); s += '<polygon id="' + p + "g" + i + '" points="' + [[xa + 16, 40], [xa + w + 16, 40], [xa + w, 150], [xa, 150]].map(q => zf(q[0]) + "," + q[1]).join(" ") + '"/>'; }
    s += zLabel("RPM", 625, 590, 46, "zsub", 2);
    ["SPD km/h", "TPS %", "AFR"].forEach((l, i) => { const x = 24 + i * 418; s += zCard(x, 690, 392, 240) + zLabel(l, x + 34, 728, 40, "zlab", 0); });
    s += zNum(p + "rpm", 58, 640, 400, 1, "", true) + zNumL(p + "mr", 9, 655, 590, 0) + zNum(p + "spd", 17, 384, 826, 2) + zNumL(p + "ms", 7, 58, 906, 0) + zNum(p + "tps", 17, 802, 826, 2) + zNum(p + "afr", 17, 1220, 826, 2);
  } else if (t === "r7") {
    s += zArcEl("", 330, 330, 214, 260, -120, 120, "", "ztrk") + zArcEl(p + "ra", 330, 330, 214, 260, -120, -120, ZC.GR);
    s += zArcEl("", 950, 330, 214, 260, -120, 120, "", "ztrk") + zArcEl(p + "rr", 950, 330, 214, 260, -120, -120, ZC.BL);
    s += zLabel("AFR", 330, 533, 46, "zlab", 1) + zLabel("RPM", 950, 533, 46, "zlab", 1);
    ["TPS %", "ECT ^C", "MAP kPa"].forEach((l, i) => { const x = 60 + i * 420; s += zLabel(l, x, 718, 40, "zlab", 0) + zRule(x, x + 360, 881); });
    s += zNum(p + "afr", 23, 330, 320, 1) + zNum(p + "rpm", 20, 950, 320, 1) + zNum(p + "tps", 17, 420, 800, 2) + zNum(p + "ect", 17, 840, 800, 2) + zNum(p + "map", 17, 1260, 800, 2);
  } else if (t === "r8") {
    for (let i = 0; i < 40; i++) s += '<rect id="' + p + "g" + i + '" x="' + (40 + i * 30) + '" y="640" width="22" height="60"/>';
    s += zLabel("km/h", 1180, 560, 60, "zsub", 2) + zLabel("RPM", 40, 733, 34, "zlab", 0);
    ["TPS %", "AFR", "ECT ^C"].forEach((l, i) => { const x = 40 + i * 410; s += zLabel(l, x, 818, 34, "zlab", 0) + zRule(x, x + 360, 926); });
    s += zNum(p + "spd", 91, 640, 330, 1) + zNumL(p + "ms", 9, 60, 560, 0) + zNumL(p + "mr", 6, 190, 733, 0) + zNum(p + "rpm", 12, 1240, 730, 2) + zNum(p + "tps", 14, 400, 870, 2) + zNum(p + "afr", 14, 810, 870, 2) + zNum(p + "ect", 14, 1220, 870, 2);
  } else if (t === "r9") {
    for (let k = 0; k < 4; k++) s += zArcEl(p + "d" + k, 640, 560, 380, 470, 0, 0, "#000");
    for (let k = 0; k < 4; k++) s += zArcEl(p + "l" + k, 640, 560, 380, 470, 0, 0, ZC_R9[k]);
    for (let i = 0; i <= 11; i++) { const q = zPt(640, 560, 335, z9Th(i * 1000)); s += zLabel(String(i), zf(q[0]), q[1], 32, "ztx", 1); }
    s += zLabel("RPM", 640, 555, 46, "zsub", 1);
    ["SPD km/h", "TPS %", "AFR"].forEach((l, i) => { const x = 24 + i * 418; s += zCard(x, 650, 392, 280) + zLabel(l, x + 34, 688, 40, "zlab", 0); });
    s += '<polygon id="' + p + 'nd" points="' + zTri(640, 560, 470, 300, 5.6, -90) + '" class="zneedle"/>';
    s += zNum(p + "rpm", 30, 640, 450, 1) + zNumL(p + "mr", 9, 640, 610, 1) + zNum(p + "spd", 20, 384, 800, 2) + zNumL(p + "ms", 7, 58, 900, 0) + zNum(p + "tps", 20, 802, 800, 2) + zNum(p + "afr", 20, 1220, 800, 2);
  } else if (t === "r10") {
    ["TPS %", "AFR", "ECT ^C"].forEach((l, k) => { const cx = 220 + k * 420; s += zArcEl("", cx, 230, 145, 175, -120, 120, "", "ztrk") + zArcEl(p + "r" + k, cx, 230, 145, 175, -120, -120, ZC.BL) + zLabel(l, cx, 366, 34, "zlab", 1); });
    s += zLabel("km/h", 620, 735, 44, "zsub", 2) + '<line x1="380" y1="782" x2="900" y2="782" class="ztx2" stroke-width="4"/>' + zLabel("RPM", 620, 925, 34, "zsub", 2);
    s += zNum(p + "tps", 12, 220, 220, 1) + zNum(p + "afr", 12, 640, 220, 1) + zNum(p + "ect", 12, 1060, 220, 1) + zNum(p + "spd", 44, 640, 600, 1) + zNumL(p + "ms", 7, 660, 735, 0) + zNum(p + "rpm", 17, 640, 846, 1) + zNumL(p + "mr", 6, 660, 925, 0);
  } else if (t === "r11") {
    s += zLabel("MAX", 40, 54, 48, "zsub", 0);
    ["RPM MAX", "MAX SPEED km/h", "MAX ECT ^C", "MIN BAT V", "MAX MAP kPa", "MAX IGN ^"].forEach((l, i) => {
      const x = 24 + (i % 2) * 630, y = 110 + Math.floor(i / 2) * 270;
      s += zCard(x, y, 602, 246) + zLabel(l, x + 36, y + 44, 40, "zlab", 0) + zNum(p + "p" + i, 23, x + 566, y + 160, 2);
    });
    s += '<rect id="' + p + 'hit" x="0" y="0" width="1280" height="960" fill="transparent"/>';
  } else if (t === "r12") {
    ["RPM", "SPEED km/h", "TPS %", "MAP kPa", "AFR", "ECT ^C", "IAT ^C", "BAT V", "INJ ms", "IGN ^", "FUEL TRIM %", "O2 V"].forEach((l, i) => {
      const x = 40 + (i % 4) * 310, y = 40 + Math.floor(i / 4) * 310;
      s += zCard(x - 10, y - 6, 300, 250) + zLabel(l, x, y + 28, 36, "zlab", 0) + zNum(p + "c" + i, 17, x + 280, y + 140, 2);
    });
  }
  return s;
}
const ZC_R9 = [ZC.BL, ZC.GR, ZC.YL, ZC.RD], Z9B = [0, 5000, 7500, 8500, 11000];
const z9Th = r => -90 + clamp(r, 0, RPM_MAXZ) / RPM_MAXZ * 180;

/* ---------- อัปเดตค่า ---------- */
const zV = (ok, f) => ok ? f() : "--";
function renderZ(t, L) {
  const p = t + "_", ok = !!L, sp = rSpeed(L), rpm = ok ? L.rpm : 0;
  const tps = ok ? String(Math.round(tpsShown(L))) : "--", afv =)NATHTML"
R"NATHTML( ok && L.af > 1 ? fx(L.af, 1) : "--", af = ok && L.af > 1 ? L.af : 0;
  const ect = ok ? (isNum(L.ect) ? L.ect : L.eot) : null, ectT = ok ? String(Math.round(ect)) : "--";
  const iat = ok && isNum(L.iat) ? String(Math.round(L.iat)) : "--", map = ok && isNum(L.map) ? String(Math.round(L.map)) : "--";
  const bat = ok ? fx(L.bat, 1) : "--", spdT = sp != null ? String(Math.round(sp)) : "--", rpmT = ok ? zRpmTxt(rpm) : "--";
  const red = rRpmCol(rpm), hotE = rEctHot(L) ? "#ff2a3a" : "";
  const T = (k, v) => rTxt(p + k, v);
  switch (t) {
    case "r5": {
      zAttr(p + "nd", "points", zTri(640, 480, 425, 352, 10.8, -120 + clamp(sp || 0, 0, 200) * 1.2));
      T("spd", spdT); T("rpm", rpmT); zFill(p + "rpm", red); T("ms", zMaxSpd()); T("mr", zMaxRpm());
      T("tps", tps); T("afr", afv); T("iat", iat); T("ect", ectT); zFill(p + "ect", hotE); T("map", map); T("bat", bat);
    } break;
    case "r6": {
      for (let i = 0; i < 16; i++) { const c = zRpmCol((i + 0.5) * 750), lit = rpm >= (i + 0.5) * 750 - 1; zAttr(p + "g" + i, "fill", lit ? c : zDim(c)); }
      T("rpm", rpmT); zFill(p + "rpm", red); T("mr", zMaxRpm()); T("spd", spdT); T("ms", zMaxSpd()); T("tps", tps); T("afr", afv);
    } break;
    case "r7": {
      const ac = zAfrCol(af), rc = zRpmCol(rpm);
      zAttr(p + "ra", "d", zArcD(330, 330, 237, -120, -120 + (ok ? zAfrFrac(af) : 0) * 240)); zStroke(p + "ra", ac);
      zAttr(p + "rr", "d", zArcD(950, 330, 237, -120, -120 + clamp(rpm / RPM_MAXZ, 0, 1) * 240)); zStroke(p + "rr", rc);
      T("afr", afv); T("rpm", rpmT); zFill(p + "rpm", red); T("tps", tps); T("ect", ectT); zFill(p + "ect", hotE); T("map", map);
    } break;
    case "r8": {
      for (let i = 0; i < 40; i++) { const c = zRpmCol((i + 0.5) * 300), lit = rpm >= (i + 0.5) * 300 - 1; zAttr(p + "g" + i, "fill", lit ? c : zDim(c)); }
      T("spd", spdT); T("ms", zMaxSpd()); T("mr", zMaxRpm()); T("rpm", rpmT); zFill(p + "rpm", red); T("tps", tps); T("afr", afv); T("ect", ectT); zFill(p + "ect", hotE);
    } break;
    case "r9": {
      for (let k = 0; k < 4; k++) {
        const t0 = z9Th(Z9B[k]) + (k ? 0.7 : 0), t1 = z9Th(Z9B[k + 1]) - (k < 3 ? 0.7 : 0), e = clamp(z9Th(rpm), t0, t1);
        zAttr(p + "d" + k, "d", zArcD(640, 560, 425, t0, t1)); zStroke(p + "d" + k, zDim(ZC_R9[k]));
        zAttr(p + "l" + k, "d", e > t0 + 0.05 ? zArcD(640, 560, 425, t0, e) : "");
      }
      zAttr(p + "nd", "points", zTri(640, 560, 470, 300, 5.6, z9Th(rpm)));
      T("rpm", rpmT); zFill(p + "rpm", red); T("mr", zMaxRpm()); T("spd", spdT); T("ms", zMaxSpd()); T("tps", tps); T("afr", afv);
    } break;
    case "r10": {
      const fr = [ok ? clamp(tps100(L) / 100, 0, 1) : 0, ok ? zAfrFrac(af) : 0, ok ? clamp(L.eot / 150, 0, 1) : 0], co = [ZC.BL, zAfrCol(af), ZC.OR];
      for (let k = 0; k < 3; k++) { zAttr(p + "r" + k, "d", zArcD(220 + k * 420, 230, 160, -120, -120 + fr[k] * 240)); zStroke(p + "r" + k, co[k]); }
      T("tps", tps); T("afr", afv); T("ect", ectT); zFill(p + "ect", hotE); T("spd", spdT); T("ms", zMaxSpd()); T("rpm", rpmT); zFill(p + "rpm", red); T("mr", zMaxRpm());
    } break;
    case "r11": {
      T("p0", PK.rpm > 0 ? zRpmTxt(PK.rpm) : "--"); T("p1", PK.spd >= 0.5 ? String(Math.round(PK.spd)) : "--"); T("p2", PK.ect > 0 ? String(Math.round(PK.ect)) : "--");
      T("p3", PK.bat < 90 ? fx(PK.bat, 1) : "--"); T("p4", PK.map > 0 ? String(Math.round(PK.map)) : "--"); T("p5", PK.ign > -90 ? fx(PK.ign, 1) : "--");
    } break;
    case "r12": {
      const v = [rpmT, spdT, tps, map, afv, ectT, iat, bat, ok ? (L.inj < 10 ? fx(L.inj, 2) : fx(L.inj, 1)) : "--", ok ? fx(L.spk, 1) : "--", ok ? sgn(trimPct(L.st), 1) : "--", ok ? fx(L.o2, 2) : "--"];
      v.forEach((x, i) => T("c" + i, x)); zFill(p + "c5", hotE);
    } break;
  }
}

/* ---------- สร้างปุ่มข้าง + ผืนผ้าใบ แล้วผูกเข้ากับระบบแท็บของ R ---------- */
(function () {
  const side = document.getElementById("rSide"), sp = side.querySelector(".sp"), wrap = document.querySelector("#v-rpages .rwrap");
  ZP.forEach(z => {
    RTABS.push(z[0]); R_GAUGE_PAGE[z[0]] = z[3];
    const b = document.createElement("button"); b.className = "sb"; b.dataset.r = z[0]; b.innerHTML = "<div>" + z[1] + "<small>" + z[2] + "</small></div>";
    side.insertBefore(b, sp);
    const v = document.createElementNS("http://www.w3.org/2000/svg", "svg"); v.setAttribute("class", "rsvg zsvg"); v.id = "rSvg-" + z[0]; v.setAttribute("viewBox", "0 0 1280 960"); v.setAttribute("preserveAspectRatio", "xMidYMid meet");
    wrap.appendChild(v);
  });
  wrap.addEventListener("click", e => {
    const sv = e.target.closest(".zsvg");
    if (sv) {                                                   // แตะที่ป้าย MAX ความเร็ว (เผื่อขอบ 16 px) = รีเซ็ตเฉพาะความเร็วสูงสุด
      const m = sv.querySelector('[id$="ms"]');
      if (m) { const r = m.getBoundingClientRect(); if (e.clientX >= r.left - 16 && e.clientX <= r.right + 16 && e.clientY >= r.top - 16 && e.clientY <= r.bottom + 16) { pkResetSpd(); toast(T("รีเซ็ตความเร็วสูงสุดแล้ว")); return; } }
    }
    if (RP.tab === "r0" && e.target.id === "r0Hit") { r0Peak = 0; S.dirty = true; }
    if (RP.tab === "r11" && e.target.closest("#rSvg-r11")) { pkReset(); toast(T("รีเซ็ตค่า MAX แล้ว")); }
  });
})();

/* ============================================================
   ไล่รถ (Drive log) + วิเคราะห์อาการ, ตั้งค่า, การนำทาง, เริ่มระบบ
   ============================================================ */
const DV = { tab: "run", viewId: null, sel: { rpm: 1, tps: 1, af: 1, spd: 1, eot: 0, lt: 0, st: 0, bat: 0, map: 0, spk: 0 }, sumT: 0 };
function driveView() {                                  // {rows, running, title}
  if (Rec.on) return { rows: Rec.rows, running: true };
  const ss = sessions();
  if (DV.viewId) { const x = ss.find(s => s.id === DV.viewId); if (x) return { rows: x.rows, running: false, sess: x }; }
  if (ss.length) return { rows: ss[0].rows, running: false, sess: ss[0] };
  return { rows: [], running: false };
}
function renderDrive() {
  const V = driveView(), rows = V.rows, st = calcStats(rows);
  $("#recPill").className = "recPill " + (Rec.on ? "on" : "idle");
  if (DV.tab === "run") {
    put("dMaxSpd", rows.length ? String(Math.round(st.maxSpd)) : "--"); put("dMaxRpm", rows.length ? Math.round(st.maxRpm).toLocaleString("en-US") : "--");
    put("dAvgAf", st.avgAf ? fx(st.avgAf, 1) : "--"); put("dMaxT", rows.length ? String(Math.round(st.maxT)) : "--");
    const dur = st.dur, xmax = Math.max(40, Math.ceil(Math.min(dur, 1e5) / 10) * 10), win = Math.min(xmax, 120), xmin = xmax > 120 ? xmax - 120 : 0;
    const rmax = Math.max(10000, Math.ceil(st.maxRpm / 2000) * 2000);
    const pts = f => rows.map(r => [r[0], f(r)]);
    drawChart($("#drvCv"), { xmin, xmax: xmin + win, xticks: tk(xmin, xmin + win, win > 60 ? 20 : 10, v => v + "s"),
      axes: [{ min: 0, max: rmax, ticks: tk(0, rmax, 2000, v => v === 0 ? "0" : v / 1000 + "k"), color: "#ff2a3a" }, { min: 0, max: 100, ticks: tk(0, 100, 20), color: "#ffe500" }],
      series: [{ pts: pts(r => r[1]), color: "#ff1a1a", ax: 0 }, { pts: pts(r => r[2]), color: "#ffe500", ax: 1 }, { pts: pts(r => r[3] * 3), color: "#1e9bff", ax: 1, w: 2.6 }],
      legend: [["RPM", "#ff1a1a"], ["AF", "#1e9bff"], ["TPS", "#ffe500"]] });
  } else if (DV.tab === "graph") renderDrvGraph(rows);
  else if (DV.tab === "sum" && nowMs() - DV.sumT > 1500) { DV.sumT = nowMs(); renderSummary(V); }
}
const GS = [["rpm", "RPM", "#ff1a1a", 1, r => r[1], 0, () => Math.max(10000, cfg.rpmMax * .8)], ["tps", "TPS", "#ffe500", 1, r => r[2], 0, () => 100], ["af", "AF", "#1e9bff", 1, r => r[3], 8, () => 20],
  ["spd", T("ความเร็ว"), "#ffffff", 1, r => r[5], 0, () => 200], ["eot", T("อุณหภูมิ"), "#ff7a00", 1, r => r[4], 0, () => 130], ["lt", "LTFT", "#36f902", 1, r => r[7], -25, () => 25],
  ["st", "STFT", "#39cdfc", 1, r => r[8], -25, () => 25], ["bat", T("แบต"), "#d608f7", 1, r => r[6], 8, () => 16], ["map", "MAP", "#37dbff", 1, r => r[9], 0, () => 110], ["spk", T("จุดระเบิด"), "#ffdd01", 1, r => r[10],)NATHTML"
R"NATHTML( 0, () => 45]];
function buildGTgl() {
  $("#gTgl").innerHTML = GS.map(g => '<button class="chip' + (DV.sel[g[0]] ? " on" : "") + '" data-g="' + g[0] + '" style="flex:0 0 auto;padding:0 12px;min-width:0;border-color:' + g[2] + '">' + g[1] + "</button>").join("");
}
function renderDrvGraph(rows) {
  const st = calcStats(rows), xmax = Math.max(40, Math.ceil(st.dur / 10) * 10), xmin = xmax > 300 ? xmax - 300 : 0;
  const series = GS.filter(g => DV.sel[g[0]]).map(g => ({ pts: rows.map(r => [r[0], (g[4](r) - g[5]) / (g[6]() - g[5]) * 100]), color: g[2], ax: 0, w: 2.8 }));
  drawChart($("#drvCv2"), { xmin, xmax, xticks: tk(xmin, xmax, (xmax - xmin) > 100 ? 60 : 10, v => v + "s"), axes: [{ min: 0, max: 100, ticks: tk(0, 100, 25, v => v + "%"), color: "#cfd8ea" }], series, pad: { l: 70, r: 24, t: 64 } });
}
function sev(level, title, text) { return '<div class="sumcard ' + level + '"><div class="dot"></div><div><h5>' + title + "</h5><p>" + text + "</p></div></div>"; }
function analyze(rows) {
  const out = [], st = S.st || {}, avg = (a, f) => a.length ? a.reduce((s, r) => s + f(r), 0) / a.length : null, sd = (a, f) => { if (a.length < 3) return 0; const m = avg(a, f); return Math.sqrt(avg(a, r => (f(r) - m) ** 2)); };
  const valid = rows.filter(r => r[3] > 5);
  if (rows.length < 20) return [sev("info", T("ข้อมูลยังน้อย"), T("ต้องมีข้อมูลอย่างน้อยประมาณ 10 วินาทีขึ้นไป — กด REC ที่แท็บ \"ไล่รถ\" แล้วขับหรือเร่งเครื่องตามปกติ จากนั้นกด หยุด"))];
  const wot = valid.filter(r => r[2] >= 70 && r[1] > 3000), cru = valid.filter(r => r[2] >= 5 && r[2] <= 35 && r[1] >= 2000 && r[1] <= 6000), idl = valid.filter(r => r[1] >= 900 && r[1] <= 2200 && r[2] < 6);
  if (wot.length >= 3) { const a = avg(wot, r => r[3]); out.push(a > 13.8 ? sev("bad", T("เปิดคันเร่งมาก: ผสมบาง (AF ") + a.toFixed(1) + ")", T("ช่วงคันเร่ง ≥70% ผสมบางกว่าเป้าหมาย 12.2–13.2 เสี่ยงร้อน/น็อค/กำลังตก ควรเติมน้ำมันที่ช่วงรอบนี้ หรือตรวจรั่วอากาศ/หัวฉีด/ปั๊ม")) :
    a < 11.5 ? sev("warn", T("เปิดคันเร่งมาก: ผสมหนา (AF ") + a.toFixed(1) + ")", T("น้ำมันหนาเกินไป เปลืองและอาจทำให้รอบแรงไม่ไป/หัวเทียนดำ ลองลดน้ำมันช่วงนี้")) : sev("ok", T("เปิดคันเร่งมาก: AF ") + a.toFixed(1) + T(" ปกติ"), T("อยู่ในช่วงที่เหมาะกับการเร่งเต็ม (ประมาณ 11.5–13.8)"))); }
  else out.push(sev("info", T("ยังไม่มีช่วงเร่งเต็ม"), T("ไม่พบข้อมูลช่วงคันเร่ง ≥70% และรอบ >3000 — ลองเร่งช่วงที่ปลอดภัยแล้วบันทึกใหม่")));
  if (cru.length >= 5) { const a = avg(cru, r => r[3]); out.push(a > 16 ? sev("bad", T("ช่วงเดินทาง: บางเกิน (AF ") + a.toFixed(1) + ")", T("อาจมีอาการสะอึก/เร่งไม่ขึ้น/ร้อน — เช็กรั่วอากาศ ท่อไอดี และค่าน้ำมันช่วงคันเร่งน้อย")) : a < 13.2 ? sev("warn", T("ช่วงเดินทาง: หนา (AF ") + a.toFixed(1) + ")", T("ช่วงคันเร่งน้อยหนากว่าปกติ อาจเปลืองน้ำมัน")) : sev("ok", T("ช่วงเดินทาง: AF ") + a.toFixed(1) + T(" ปกติ"), T("ผสมอยู่ในช่วงประหยัด/ลื่น (ประมาณ 13.2–16)"))); }
  if (idl.length >= 5) { const s = sd(idl, r => r[3]); out.push(s > 1.2 ? sev("warn", T("รอบเดินเบา: AF แกว่ง (±") + s.toFixed(1) + ")", T("เดินเบาไม่นิ่ง/สะดุด — ตรวจหัวเทียน หัวฉีด รั่วอากาศ และสายเซ็นเซอร์ O2")) : sev("ok", T("รอบเดินเบา: นิ่งดี"), T("AF แกว่งเพียง ±") + s.toFixed(1))); }
  const lt = avg(rows, r => Math.abs(r[7])), sts = sd(rows, r => r[8]);
  out.push(lt > 8 ? sev("bad", T("ค่าชดเชยระยะยาว (LTFT) สูง: เฉลี่ย ±") + lt.toFixed(1) + "%", T("ECU ต้องชดเชยมาก แปลว่าการจ่ายน้ำมัน/อากาศผิดจากแมพ — ตรวจรั่วอากาศ หัวฉีดตัน ปั๊มอ่อน หรือรีเซ็ตค่าเรียนรู้")) : lt > 4 ? sev("warn", T("LTFT ค่อนข้างสูง ±") + lt.toFixed(1) + "%", T("เริ่มชดเชยมากกว่าปกติ ควรติดตามต่อ")) : sev("ok", T("ค่าชดเชย (LTFT) ปกติ"), T("เฉลี่ย ±") + lt.toFixed(1) + "%"));
  if (sts > 6) out.push(sev("warn", T("STFT แกว่งมาก (σ ") + sts.toFixed(1) + "%)", T("ค่าชดเชยระยะสั้นแกว่ง อาจเป็นเซ็นเซอร์ O2 เริ่มเสื่อม/โหมดเด้ง (ยังไม่ล็อกโหมด)")));
  const bn = rows.filter(r => r[12]).length; if (bn > rows.length * .2) out.push(sev("warn", T("โหมดเด้ง ") + Math.round(bn / rows.length * 100) + T("% ของเวลา"), T("ECU ยังไม่ล็อกโหมด — ควรล็อกโหมดด่วนก่อนไล่รถเพื่อให้ผลแม่นยำ")));
  const mt = Math.max.apply(null, rows.map(r => r[4])), lim = st.tC || 110;
  out.push(mt >= lim ? sev("bad", T("อุณหภูมิสูงสุด ") + mt.toFixed(0) + T("°C (เกินที่ตั้งเตือน ") + lim + "°C)", T("เครื่องร้อน — ตรวจน้ำหล่อเย็น/น้ำมันเครื่อง พัดลม และอย่าเร่งต่อเนื่อง")) : mt >= lim - 12 ? sev("warn", T("อุณหภูมิสูงสุด ") + mt.toFixed(0) + T("°C ใกล้ค่าเตือน"), T("ควรระวังการเร่งหนักต่อเนื่อง")) : sev("ok", T("อุณหภูมิสูงสุด ") + mt.toFixed(0) + T("°C ปกติ"), T("ต่ำกว่าค่าเตือน ") + lim + "°C"));
  const mr = Math.max.apply(null, rows.map(r => r[1])), sr = st.sR || 9000, over = rows.filter(r => r[1] >= sr).length;
  if (over) out.push(sev("info", T("รอบเกินจุดเปลี่ยนเกียร์ ") + over + T(" ตัวอย่าง"), T("รอบสูงสุด ") + Math.round(mr).toLocaleString("en-US") + T(" rpm (ตั้งเตือนไว้ที่ ") + sr + ")"));
  const bmin = Math.min.apply(null, rows.map(r => r[6]).filter(v => v > 1)); if (isFinite(bmin) && bmin < cfg.battLow) out.push(sev("warn", T("แบตเตอรี่ต่ำสุด ") + bmin.toFixed(1) + " V", T("แรงดันต่ำขณะวิ่ง ตรวจชุดชาร์จ/แบตเตอรี่")));
  if (S.dtc && S.dtc.valid && S.dtc.cur.length) out.push(sev("bad", T("พบ DTC ") + S.dtc.cur.length + T(" รายการ"), S.dtc.cur.map(d => { const x = dtcInfo(d); return x.code + " " + x.desc; }).join(" , ") + T(" — ดูที่หน้า DTC")));
  return out;
}
function renderSummary(V) {
  const ss = sessions(); let h = analyze(V.rows).join("");
  h += T('<div class="sessions"><h5>การไล่รถที่บันทึกไว้') + "</h5>" + (ss.length ? ss.map(s => '<div class="srow"><div class="grow"><b>' + new Date(s.t0).toLocaleString("th-TH", { dateStyle: "short", timeStyle: "short" }) + "</b> — " + fmtDur(s.st.dur) + T(" นาที<small>เร็วสุด ") + Math.round(s.st.maxSpd) + " km/h • " + Math.round(s.st.maxRpm) + T(" rpm • AF เฉลี่ย ") + fx(s.st.avgAf, 1) + " • " + Math.round(s.st.maxT) + "°C</small></div>" +
    '<button class="btn sm" data-sopen="' + s.id + T('">ดู</button><button class="btn sm ghost" data-scsv="') + s.id + '">CSV</button><button class="btn sm red" data-sdel="' + s.id + T('">ลบ</button></div>')).join("") : T('<div class="note">ยังไม่มีข้อมูล — กด REC ที่แท็บ "ไล่รถ"</div>')) + "</div>";
  $("#sumWrap").innerHTML = h;
}
function setDvTab(t) {
  DV.tab = t; $$("#drvTabs .tabb").forEach(b => b.classList.toggle("on", b.dataset.dv === t));
  ["run", "graph", "sum"].forEach(k => $("#dv-" + k).classList.toggle("on", k === t)); DV.sumT = 0; S.dirty = true;
}
function initDrive() {
  $$("#drvTabs .tabb").forEach(b => b.onclick = () => setDvTab(b.dataset.dv));
  $("#recPill").onclick = () => { if (Rec.on) return; if (S.link !== "on") toast(T("ยังไม่ได้เชื่อมต่อเกจ — จะบันทึกเมื่อมีข้อมูล")); recStart(); };
  $("#recStop").onclick = () => { if (Rec.on) recStop(); else toast(T("ยังไม่ได้เริ่มบันทึก (กด REC)")); };
  buildGTgl();
  $("#gTgl").onclick = e => { const b = e.target.closest("button"); if (!b) return; DV.sel[b.dataset.g] = DV.sel[b.dataset.g] ? 0 : 1; b.classList.toggle("on"); S.dirty = true; };
  $("#sumWrap").onclick = async e => {
    const b = e.target.closest("button"); if (!b) return; const ss = sessions();
    if (b.dataset.sopen) { DV.viewId = +b.dataset.sopen; DV.sumT = 0; toast(T("แสดงการไล่รถที่เลือก")); setDvTab("run"); }
    else if (b.dataset.scsv) { const s = ss.find(x => x.id === +b.dataset.scsv); if (s) exportCsv(s.rows, "nat-drive-" + s.id + ".csv"); }
    else if (b.dataset.sdel && await confirmBox(T("ลบการไล่รถนี้?"), T("ลบ"))) { LS.set("nat.sess", JSON.stringify(ss.filter(x => x.id !== +b.dataset.sdel))); if (DV.viewId === +b.dataset.sdel) DV.viewId = null; DV.sumT = 0; S.dirty = true; }
  };
  window.onSessions = () => { DV.sumT = 0; DV.viewId = null; S.dirty = true; };
}

/* ============================================================
   ตั้งค่า
   ============================================================ */
const SETT = { theme: T("สีหน้าจอเกจ"), ui: T("ตั้งค่าการแสดงผล (UI)"), log: T("ตั้งค่าการเก็บข้อมูล / Log"), veh: T("เลือกโมเดลรถ / โปรโตคอล"), conn: T("การเชื่อมต่อ ECU / เกจ ()NATHTML"
R"NATHTML(Wi-Fi)"), alert: T("แจ้งเตือน (เตือนความร้อน/น้ำมันหนา)"), flash: T("แฟลช ECU ผ่าน Wi-Fi"), sdfiles: T("ไฟล์ในการ์ด SD"), logo: T("เปลี่ยนโลโก้หน้าบูตของเกจ"), wifi: T("เปลี่ยนชื่อ / รหัส Wi-Fi ของเกจ"), about: T("เกี่ยวกับแอป") };
let setSub = null;
const oh = (t, sub, right) => '<div class="opt"><div class="t">' + t + (sub ? "<small>" + sub + "</small>" : "") + '</div><div class="r">' + (right || "") + "</div></div>";
const osw = (id, on) => '<div class="sw' + (on ? " on" : "") + '" data-sw="' + id + '"></div>';
const oseg = (id, arr, cur) => '<div class="seg">' + arr.map(a => '<button data-seg="' + id + '" data-v="' + a[0] + '" class="' + (String(a[0]) === String(cur) ? "on" : "") + '">' + a[1] + "</button>").join("") + "</div>";
const ostep = (id, val, unit) => '<button class="stepbtn" data-st="' + id + '" data-d="-1">−</button><span class="val num">' + val + (unit || "") + '</span><button class="stepbtn" data-st="' + id + '" data-d="1">+</button>';
const obtn = (act, label, cls) => '<button class="btn sm ' + (cls || "") + '" data-act="' + act + '">' + label + "</button>";
const okv = (k, v) => '<div class="kv"><span>' + k + "</span><b>" + v + "</b></div>";
function fmtUp(s) { return pad2(Math.floor(s / 3600)) + ":" + pad2(Math.floor(s / 60 % 60)) + ":" + pad2(Math.floor(s % 60)); }
const GPSTXT = { off: T("ปิด"), ok: T("ได้สัญญาณ"), wait: T("รอสัญญาณ…"), denied: T("ไม่ได้รับอนุญาต"), nosupport: T("ใช้ไม่ได้ในหน้าเว็บนี้ (ต้องใช้แอป)") };
function renderSetSub() {
  if (setSub === "flash" || setSub === "sdfiles" || setSub === "logo" || setSub === "theme" || setSub === "wifi") return;   // หน้าแฟลช/โลโก้/ธีมมีกล่องของตัวเอง ไม่วาดซ้ำ
  const st = S.st || {}, box = $("#setOpts"); let h = "";
  switch (setSub) {
    case "rot": {
      const on = S.link === "on" && st.rot != null, cur = st.rot ? 1 : 0;
      const card = (v, name) => '<button data-rot="' + v + '" style="flex:1;padding:14px;border-radius:16px;background:#070b12;color:#fff;border:3px solid ' + (on && cur === v ? "#2f8dff" : "#1b3a6e") + '"><img src="' + ROT.img + '" alt="หน้าโฮม" style="display:block;width:100%;height:230px;object-fit:contain;margin-bottom:8px;transform:rotate(' + v * 180 + 'deg)"><div style="font-size:27px;font-weight:700">' + (on && cur === v ? "● " : "○ ") + name + '</div></button>';
      const btn = (v, t) => '<button data-rot="' + v + '" class="opt" style="justify-content:center;color:inherit;font-size:24px">' + t + '</button>';
      h = '<div style="display:flex;gap:12px">' + card(0, "ปกติ (0°)") + card(1, "กลับหัว (180°)") + '</div>';
      if (!on) h += oh("กรุณาเชื่อมต่อเกจก่อน", "", "");
      else if (st.calp) h += oh("รอเช็คทัชที่จอเกจ", "แตะ 5 จุดภายใน 60 วินาที", "") + btn("x", "ยกเลิก กลับเป็นค่าเดิม");
      else if (ROT.ask != null && ROT.ask !== cur) h += oh("เกจจะรีสตาร์ท แล้วให้เช็คทัช 1 ครั้ง", "เปลี่ยนตอนจอดรถเท่านั้น ถ้าเกจไม่รีสตาร์ท ให้ตรวจว่ารถไม่ได้วิ่งและไม่ได้แฟลช ECU", "") + btn("ok", "ยืนยัน");
      break;
    }
    case "ui":
      h = oh(T("โหมดกลางวัน"), T("พื้นสว่าง อ่านง่ายกลางแดด — แอปและหน้าจอเกจเปลี่ยนพร้อมกัน"), osw("day", cfg.day)) +
        oh(T("ความสว่างหน้าจอเกจ"), T("ปรับที่ตัวเกจ (บันทึกในเกจ)"), '<input type="range" min="10" max="255" value="' + (st.bri || 200) + '" data-rng="bri">') +
        oh(T("ภาษา / Language"), T("เปลี่ยนทั้งแอปและหน้าจอเกจพร้อมกัน"), oseg("lang", [[0, "English"], [1, "ไทย"]], LANG === "th" ? 1 : 0)) +
        oh(T("ค้างหน้าจอแอปไว้"), T("ไม่ให้จอมือถือดับขณะใช้งาน"), osw("wake", cfg.wake)) +
        oh(T("เริ่มโซนสีแดงของวงรอบ"), T("สีของวงรอบบนหน้า Home"), ostep("redStart", cfg.redStart)) +
        oh(T("รอบสูงสุดของวงรอบ"), "", oseg("rpmMax", [[10000, "10,000"], [11000, "11,000"], [12000, "12,000"], [14000, "14,000"]], cfg.rpmMax)) +
        oh(T("แสดงเต็มจอ"), "", obtn("fs", T("เต็มจอ"))) +
        oh(T("รีเซ็ตทัชหน้าจอเกจ"), T("ปรับทัช 5 จุดที่ตัวเกจ (ตั้งค่า > DISPLAY > TOUCH) ; ถ้าปรับแล้วกดไม่ตรง กดนี่เพื่อกลับค่าโรงงาน"), obtn("touchrst", T("รีเซ็ตทัช"), "red"));
      break;
    case "log":
      h = oh(T("อัตราเก็บข้อมูลขณะ REC"), T("ครั้งต่อวินาที"), oseg("logHz", [[1, "1 Hz"], [2, "2 Hz"], [5, "5 Hz"]], cfg.logHz)) +
        oh(T("เวลาสูงสุดต่อรอบ"), T("หยุดบันทึกอัตโนมัติเมื่อครบ"), oseg("logMax", [[5, T("5 นาที")], [10, "10"], [20, "20"], [30, "30"]], cfg.logMax)) +
        oh(T("เริ่ม/หยุด REC อัตโนมัติ"), T("เริ่มเมื่อเครื่องติด หยุดเมื่อดับเกิน 10 วินาที"), osw("autoRec", cfg.autoRec)) +
        oh(T("บันทึกตารางแมพ AF ที่เกจ"), T("เกจบันทึก AF/INJ/IGT ตามรอบ×TPS ตลอดเวลา"), osw("rec", st.rec)) +
        oh(T("เซฟ / ล้างตารางแมพที่เกจ"), T("จำนวนช่องที่มีข้อมูล ") + (st.cells || 0), obtn("msave", T("เซฟแมพ")) + obtn("mclr", T("ล้างแมพ"), "red")) +
        oh(T("การไล่รถที่เก็บในแอป"), sessions().length + T(" รายการ"), obtn("csvlast", T("ส่งออก CSV"), "ghost") + obtn("clrsess", T("ล้างทั้งหมด"), "red"));
      break;
    case "veh":
      h = oh(T("รุ่นรถ (วิธีอ่านอุณหภูมิเครื่อง ECT)"), T("เลือกให้ตรงกับรถ มีผลกับค่าอุณหภูมิ"), oseg("veh", [[1, T("ออโต้")], [2, T("ออโต้ (Giorno)")], [0, T("เกียร์")]], st.veh != null ? st.veh : 1)) +
        oh(T("โปรโตคอล"), "Honda PGM-FI K-Line 10400 baud 8N1", '<b style="color:#ffd400;font-size:22px">K-Line</b>') +
        oh(T("เปิดอ่าน ECU"), T("ปิดเพื่อหยุดสื่อสาร K-Line"), osw("ecuOn", st.ecuOn));
      break;
    case "conn": {
      const L = S.live, es = S.link !== "on" ? "—" : !L ? "—" : [T("ปิด"), T("กำลังเชื่อมต่อ"), T("เชื่อมต่อแล้ว"), T("โหมดทดลอง")][L.s];
      h = oh(T("สถานะเกจ"), S.link === "on" ? T("ต่อ Wi-Fi {0} แล้ว").replace("{0}", st.ssid || "NAT-GAUGE") : T("ยังไม่ได้เชื่อมต่อ"), '<b style="color:' + (S.link === "on" ? "#2cf53a" : "#ff3b3b") + ';font-size:24px">' + (S.link === "on" ? "ONLINE" : "OFFLINE") + "</b>") +
        oh(T("สถานะ ECU"), T("จำนวนมือถือที่ต่อเกจ: ") + (st.cl != null ? st.cl : "--"), '<b style="color:#ffd400;font-size:24px">' + es + "</b>") +
        oh(T("ที่อยู่เกจ (IP)"), T("ค่าเริ่มต้น 192.168.4.1 — Wi-Fi: ") + (st.ssid || cfg.wifiName || "NAT-GAUGE"), '<input type="text" id="ipIn" inputmode="decimal" autocomplete="off" autocapitalize="off" spellcheck="false" placeholder="192.168.4.1" value="' + (cfg.ip || "") + '">' + obtn("reconn", T("เชื่อมต่อใหม่"))) +
        oh(T("ต่อ ECU ใหม่"), T("เริ่มเซสชัน K-Line อีกครั้ง"), obtn("ecure", T("ต่อ ECU ใหม่"))) +
        oh(T("ใช้ GPS มือถือวัดความเร็ว"), T("สถานะ: ") + (GPSTXT[S.gps.state] || "--"), osw("gps", cfg.gps)) +
        oh(T("แหล่งความเร็ว (เกจและแอป)"), T("อัตโนมัติ = โมดูล GPS > มือถือ > ECU"), oseg("spd", [[0, T("อัตโนมัติ")], [1, "ECU"], [2, T("มือถือ")], [3, T("โมดูล GPS")]], st.spd || 0)) +
        oh(T("โมดูล GPS ที่เกจ (NEO-6M)"), T("ต่อ TX ของโมดูลเข้า IO35 ของเกจ"), '<b style="color:' + (st.gfx ? "#2cf53a" : st.gok ? "#ffd400" : "#ff3b3b") + ';font-size:22px">' + (st.gfx ? T("ล็อกแล้ว · ") + st.gsat + T(" ดาว") : st.gok ? T("กำลังหาดาว…") : T("ไม่พบโมดูล")) + "</b>");
    } break;
    case "alert":
      h = oh(T("เตือนเครื่องร้อน"), T("เกจเตือนที่จอด้วย"), osw("tOn", st.tOn)) + oh(T("อุณหภูมิที่เตือน"), "", ostep("tC", st.tC != null ? st.tC : 110, "°C")) +
        oh(T("เตือนเปลี่ยนเกียร์"), "", osw("sOn", st.sOn)) + oh(T("รอบที่เตือน"), "", ostep("sR", st.sR != null ? st.sR : 9000)) +
        oh(T("เตือนผสมบาง (AF สูง)"), T("ตอนคันเร่ง ≥60% ในแอป"), osw("afLeanOn", cfg.afLeanOn)) + oh(T("AF บางกว่า"), "", ostep("afLean", cfg.afLean.toFixed(1))) +
        oh(T("เตือนน้ำมันหนา (AF ต่ำ)"), "", osw("afRichOn", cfg.afRichOn)) + oh(T("AF หนากว่า"), "", ostep("afRich", cfg.afRich.toFixed(1))) +
        oh(T("เตือนแบตเตอรี่ต่ำ"), "", osw("battOn", cfg.battOn)) + oh(T("แรงดันต่ำกว่า"), "", ostep("battLow", cfg.battLow.toFixed(1), " V")) +
        oh(T("สั่นเมื่อเตือน"), "", osw("vib", cfg.vib)) + oh(T("เสียงบี๊บเมื่อเตือน"), "", osw("beep", cfg.beep)) + oh(T("ทดสอบการแจ้งเตือน"), "", obtn("testal", T("ทดสอบ")));
      break;
    case "about":
      h = '<div class="about"><svg class="logo" style="height:64px" viewBox="0 0 270 52">' + $(".)NATHTML"
R"NATHTML(logo").innerHTML + T('</svg><div style="font-size:24px;font-weight:700">NAT Smart Gauge</div><div class="note">เวอร์ชันแอป 2.0.0 — เกจส่งเฉพาะค่า หน้าจอวาดบนมือถือ</div></div>') +
        '<div class="box">' + okv(T("รหัส ECU"), (st.id || "--") + (st.mdl ? "  (" + st.mdl + ")" : "")) + okv(T("จำนวนแฟลช ECU"), st.fl >= 0 && st.fl != null ? st.fl : "--") + okv(T("อัตราอ่าน ECU"), st.rate != null ? fx(st.rate, 1) + " Hz" : "--") + okv(T("ข้อผิดพลาดการอ่าน"), st.err != null ? st.err : "--") +
        okv(T("หน่วยความจำว่างของเกจ"), st.heap ? Math.round(st.heap / 1024) + " KB" : "--") + okv(T("เกจเปิดมานาน"), st.up != null ? fmtUp(st.up) : "--") + okv(T("Wi-Fi เกจ"), st.ssid || "--") + okv(T("ตัวอย่างแมพที่เกจ"), st.pts != null ? st.pts : "--") + "</div>" +
        T('<div class="note">ค่า MAP / IAT / ความเร็วจาก ECU แสดงเมื่อเกจส่งมา; ความเร็วบนแอปใช้ GPS มือถือ</div>');
      break;
  }
  if (box._h !== h) { box.innerHTML = h; box._h = h; injectIcons(box); }
}
const ROT = { ask: null, img: "data:image/svg+xml;base64,PHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHZpZXdCb3g9IjAgMCAzMjAgMjQwIiBmb250LWZhbWlseT0ic2Fucy1zZXJpZiIgZm9udC13ZWlnaHQ9ImJvbGQiPjxyZWN0IHdpZHRoPSIzMjAiIGhlaWdodD0iMjQwIiBmaWxsPSIjMDUwNzBjIi8+PHBhdGggZD0iTTI5LjcgOTcuMyBMMzIuMyA3OC41IEw0Ny44IDgzLjAgTDQ1LjggOTcuM1oiIGZpbGw9IiMwMDQ0YWMiIG9wYWNpdHk9IjEiLz48cGF0aCBkPSJNMjMuMyA5Ny4yIEwyNi4yIDc2LjggTDMwLjYgNzguMCBMMjcuOSA5Ny4zWiIgZmlsbD0iIzAwNDRhYyIgb3BhY2l0eT0iMSIvPjxwYXRoIGQ9Ik0zMy4zIDc1LjQgTDQxLjcgNTguNSBMNTUuMCA2Ny42IEw0OC42IDgwLjZaIiBmaWxsPSIjMDAwMDdiIiBvcGFjaXR5PSIxIi8+PHBhdGggZD0iTTI3LjIgNzMuNCBMMzYuNCA1NC45IEw0MC4yIDU3LjUgTDMxLjYgNzQuOVoiIGZpbGw9IiMwMDA0N2IiIG9wYWNpdHk9IjEiLz48cGF0aCBkPSJNNDMuNiA1NS45IEw1Ny4wIDQyLjUgTDY2LjcgNTUuMyBMNTYuNSA2NS41WiIgZmlsbD0iIzAwMDg3YiIgb3BhY2l0eT0iMSIvPjxwYXRoIGQ9Ik0zOC41IDUyLjAgTDUzLjEgMzcuNCBMNTUuOSA0MS4wIEw0Mi4yIDU0LjhaIiBmaWxsPSIjMDAxMDYyIiBvcGFjaXR5PSIxIi8+PHBhdGggZD0iTTU5LjYgNDAuNSBMNzYuNSAzMi4wIEw4MS43IDQ3LjMgTDY4LjcgNTMuOFoiIGZpbGw9IiMwMDE0ODMiIG9wYWNpdHk9IjEiLz48cGF0aCBkPSJNNTYuMCAzNS4zIEw3NC40IDI2LjAgTDc1LjkgMzAuMyBMNTguNiAzOS4xWiIgZmlsbD0iIzAwMWNmZiIgb3BhY2l0eT0iMSIvPjxwYXRoIGQ9Ik03OS42IDMxLjAgTDk4LjMgMjguMyBMOTguNCA0NC40IEw4NC4xIDQ2LjVaIiBmaWxsPSIjMDA0NGFjIiBvcGFjaXR5PSIxIi8+PHBhdGggZD0iTTc3LjggMjQuOSBMOTguMiAyMS45IEw5OC4zIDI2LjUgTDc5LjEgMjkuM1oiIGZpbGw9IiMwMDQ0YWMiIG9wYWNpdHk9IjEiLz48cGF0aCBkPSJNMTA1LjYgMjguMCBMMTMzLjEgMjguMCBMMTI4LjYgNDQuMCBMMTAxLjEgNDQuMFoiIGZpbGw9IiMwMDAwN2IiIG9wYWNpdHk9IjEiLz48cGF0aCBkPSJNMTA3LjMgMjIuMCBMMTM0LjggMjIuMCBMMTMzLjYgMjYuMCBMMTA2LjEgMjYuMFoiIGZpbGw9IiMwMDA0N2IiIG9wYWNpdHk9IjEiLz48dGV4dCB4PSIxMTguMSIgeT0iMTQiIGZvbnQtc2l6ZT0iNyIgZmlsbD0iIzhhOTNhNiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPjU8L3RleHQ+PHBhdGggZD0iTTEzNS4zIDI4LjAgTDE2Mi44IDI4LjAgTDE1OC4zIDQ0LjAgTDEzMC44IDQ0LjBaIiBmaWxsPSIjMDAwODdiIiBvcGFjaXR5PSIxIi8+PHBhdGggZD0iTTEzNy4wIDIyLjAgTDE2NC41IDIyLjAgTDE2My40IDI2LjAgTDEzNS45IDI2LjBaIiBmaWxsPSIjMDAxMDYyIiBvcGFjaXR5PSIxIi8+PHRleHQgeD0iMTQ3Ljg1IiB5PSIxNCIgZm9udC1zaXplPSI3IiBmaWxsPSIjOGE5M2E2IiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+NjwvdGV4dD48cGF0aCBkPSJNMTY1LjEgMjguMCBMMTkyLjYgMjguMCBMMTg4LjEgNDQuMCBMMTYwLjYgNDQuMFoiIGZpbGw9IiMwMDE0ODMiIG9wYWNpdHk9IjAuMjIiLz48cGF0aCBkPSJNMTY2LjggMjIuMCBMMTk0LjMgMjIuMCBMMTkzLjEgMjYuMCBMMTY1LjYgMjYuMFoiIGZpbGw9IiMwMDFjZmYiIG9wYWNpdHk9IjAuMjIiLz48dGV4dCB4PSIxNzcuNiIgeT0iMTQiIGZvbnQtc2l6ZT0iNyIgZmlsbD0iIzhhOTNhNiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPjc8L3RleHQ+PHBhdGggZD0iTTE5NC44IDI4LjAgTDIyMi4zIDI4LjAgTDIxNy44IDQ0LjAgTDE5MC4zIDQ0LjBaIiBmaWxsPSIjMDA0NGFjIiBvcGFjaXR5PSIwLjIyIi8+PHBhdGggZD0iTTE5Ni41IDIyLjAgTDIyNC4wIDIyLjAgTDIyMi45IDI2LjAgTDE5NS40IDI2LjBaIiBmaWxsPSIjMDA0NGFjIiBvcGFjaXR5PSIwLjIyIi8+PHRleHQgeD0iMjA3LjM1IiB5PSIxNCIgZm9udC1zaXplPSI3IiBmaWxsPSIjOGE5M2E2IiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+ODwvdGV4dD48cGF0aCBkPSJNMjI0LjYgMjguMCBMMjUyLjEgMjguMCBMMjQ3LjYgNDQuMCBMMjIwLjEgNDQuMFoiIGZpbGw9IiMwMDAwN2IiIG9wYWNpdHk9IjAuMjIiLz48cGF0aCBkPSJNMjI2LjMgMjIuMCBMMjUzLjggMjIuMCBMMjUyLjYgMjYuMCBMMjI1LjEgMjYuMFoiIGZpbGw9IiMwMDA0N2IiIG9wYWNpdHk9IjAuMjIiLz48dGV4dCB4PSIyMzcuMSIgeT0iMTQiIGZvbnQtc2l6ZT0iNyIgZmlsbD0iIzhhOTNhNiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPjk8L3RleHQ+PHBhdGggZD0iTTI1NC4zIDI4LjAgTDI4MS44IDI4LjAgTDI3Ny40IDQ0LjAgTDI0OS44IDQ0LjBaIiBmaWxsPSIjMDAwODdiIiBvcGFjaXR5PSIwLjIyIi8+PHBhdGggZD0iTTI1Ni4wIDIyLjAgTDI4My41IDIyLjAgTDI4Mi40IDI2LjAgTDI1NC45IDI2LjBaIiBmaWxsPSIjMDAxMDYyIiBvcGFjaXR5PSIwLjIyIi8+PHRleHQgeD0iMjY2Ljg1IiB5PSIxNCIgZm9udC1zaXplPSI3IiBmaWxsPSIjOGE5M2E2IiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+MTA8L3RleHQ+PHBhdGggZD0iTTI4NC4xIDI4LjAgTDMxMS42IDI4LjAgTDMwNy4xIDQ0LjAgTDI3OS42IDQ0LjBaIiBmaWxsPSIjMDAxNDgzIiBvcGFjaXR5PSIwLjIyIi8+PHBhdGggZD0iTTI4NS44IDIyLjAgTDMxMy4zIDIyLjAgTDMxMi4xIDI2LjAgTDI4NC42IDI2LjBaIiBmaWxsPSIjMDAxY2ZmIiBvcGFjaXR5PSIwLjIyIi8+PHRleHQgeD0iMjk2LjYiIHk9IjE0IiBmb250LXNpemU9IjciIGZpbGw9IiM4YTkzYTYiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj4xMTwvdGV4dD48dGV4dCB4PSIxMy4zMDA1MjE1MDQ0OTMxNDgiIHk9Ijk3LjIwMTIwMDIzODg1Njg0IiBmb250LXNpemU9IjciIGZpbGw9IiM4YTkzYTYiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj4wPC90ZXh0Pjx0ZXh0IHg9IjE3Ljc3MTAyNDEwMzE3OTQ3IiB5PSI3MC4xOTcwODMxMjQwODUyMiIgZm9udC1zaXplPSI3IiBmaWxsPSIjOGE5M2E2IiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+MTwvdGV4dD48dGV4dCB4PSIzMC41MzY4MDAzMzk5NTE3NCIgeT0iNDUuOTg0NjM0MDE4MTg0NjY0IiBmb250LXNpemU9IjciIGZpbGw9IiM4YTkzYTYiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj4yPC90ZXh0Pjx0ZXh0IHg9IjUwLjI5MjU3NTQyMzQ1NDU0IiB5PSIyNy4wMzk1MjY4NTM0NTE3OSIgZm9udC1zaXplPSI3IiBmaWxsPSIjOGE5M2E2IiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+MzwvdGV4dD48dGV4dCB4PSI3NS4wMTgzNjEzMjMwNDE5NyIgeT0iMTUuMjk4ODYwNTA2MDUzNjg2IiBmb250LXNpemU9IjciIGZpbGw9IiM4YTkzYTYiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj40PC90ZXh0PjxyZWN0IHg9IjYiIHk9IjExOCIgd2lkdGg9Ijc0IiBoZWlnaHQ9IjU0IiByeD0iNSIgZmlsbD0iIzBiMTAxOCIgc3Ryb2tlPSIjMmE1YTljIi8+PHRleHQgeD0iMTEiIHk9IjEyNyIgZm9udC1zaXplPSI4IiBmaWxsPSIjZmZlNTAwIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj5TUEVFRDwvdGV4dD48dGV4dCB4PSI3NSIgeT0iMTU2IiBmb250LXNpemU9IjE5IiBmaWxsPSIjZmZmIiB0ZXh0LWFuY2hvcj0iZW5kIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+ODY8L3RleHQ+PHJlY3QgeD0iODQiIHk9IjExOCIgd2lkdGg9Ijc0IiBoZWlnaHQ9IjU0IiByeD0iNSIgZmlsbD0iIzBiMTAxOCIgc3Ryb2tlPSIjMmE1YTljIi8+PHRleHQgeD0iODkiIHk9IjEyNyIgZm9udC1zaXplPSI4IiBmaWxsPSIjZmZlNTAwIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj5BRlI8L3RleHQ+PHRleHQgeD0iMTUzIiB5PSIxNTYiIGZvbnQtc2l6ZT0iMTkiIGZpbGw9IiNmZmYiIHRleHQtYW5jaG9yPSJlbmQiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj4xNC4yPC90ZXh0PjxyZWN0IHg9IjE2MiIgeT0iMTE4IiB3aWR0aD0iNzQiIGhlaWdodD0iNTQiIHJ4PSI1IiBmaWxsPSIjMGIxMDE4IiBzdHJva2U9IiMyYTVhOWMiLz48dGV4dCB4PSIxNjciIHk9IjEyNyIgZm9udC1zaXplPSI4IiBmaWxsPSIjZmZlNTAwIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj5FQ1QgQzwvdGV4dD48dGV4dCB4PSIyMzEiIHk9IjE1NiIgZm9udC1zaXplPSIxOSIgZmlsbD0iI2ZmZiIgdGV4dC1hbmNob3I9ImVuZCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPjg4PC90ZXh0PjxyZWN0IHg9IjI0MCIgeT0iMTE4IiB3aWR0aD0iNzQiIGhlaWdodD0iNTQiIHJ4PSI1IiBmaWxsPSIjMGIxMDE4IiBzdHJva2U9IiMyYTVhOWMiLz48dGV4dCB4PSIyNDUiIHk9IjEyNyIgZm9udC1zaXplPSI4IiBmaWxsPSIjZmZlNTAwIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj5UUFMgJTwvdGV4dD48dGV4dCB4PSIzMDkiIHk9IjE1NiIgZm9udC1zaXplPSIxOSIgZmlsbD0iI2ZmZiIgdGV4dC1hbmNob3I9ImVuZCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPjM1PC90ZXh0PjxyZWN0IHg9IjYiIHk9IjE3OCIgd2lkdGg9IjYwIiBoZWlnaHQ9IjU0IiByeD0iNSIgZmlsbD0iIzBiMTAxOCIgc3Ryb2tlPSIjMmE1YTljIi8+PHRleHQgeD0iMTEiIHk9IjE4NyIgZm9udC1zaXplPSI4IiBmaWxsPSIjZmZlNTAwIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj5CQVQgVjwvdGV4dD48dGV4dCB4PSI2MSIgeT0iMjE2IiBmb250LXNpemU9IjE1IiBmaWxsPSIjZmZmIiB0ZXh0LWFuY2hvcj0iZW5kIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+MTQuMjwvdGV4dD48cmVjdCB4PSI2OCIgeT0iMTc4IiB3aWR0aD0iNjAiIGhlaWdodD0iNTQiIHJ4PSI1IiBmaWx)NATHTML"
R"NATHTML(sPSIjMGIxMDE4IiBzdHJva2U9IiMyYTVhOWMiLz48dGV4dCB4PSI3MyIgeT0iMTg3IiBmb250LXNpemU9IjgiIGZpbGw9IiNmZmU1MDAiIHRleHQtYW5jaG9yPSJzdGFydCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPklOSiBtczwvdGV4dD48dGV4dCB4PSIxMjMiIHk9IjIxNiIgZm9udC1zaXplPSIxNSIgZmlsbD0iI2ZmZiIgdGV4dC1hbmNob3I9ImVuZCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPjIuNDU8L3RleHQ+PHJlY3QgeD0iMTMwIiB5PSIxNzgiIHdpZHRoPSI2MCIgaGVpZ2h0PSI1NCIgcng9IjUiIGZpbGw9IiMwYjEwMTgiIHN0cm9rZT0iIzJhNWE5YyIvPjx0ZXh0IHg9IjEzNSIgeT0iMTg3IiBmb250LXNpemU9IjgiIGZpbGw9IiNmZmU1MDAiIHRleHQtYW5jaG9yPSJzdGFydCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPklHTjwvdGV4dD48dGV4dCB4PSIxODUiIHk9IjIxNiIgZm9udC1zaXplPSIxNSIgZmlsbD0iI2ZmZiIgdGV4dC1hbmNob3I9ImVuZCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPjE4LjU8L3RleHQ+PHJlY3QgeD0iMTkyIiB5PSIxNzgiIHdpZHRoPSI2MCIgaGVpZ2h0PSI1NCIgcng9IjUiIGZpbGw9IiMwYjEwMTgiIHN0cm9rZT0iIzJhNWE5YyIvPjx0ZXh0IHg9IjE5NyIgeT0iMTg3IiBmb250LXNpemU9IjgiIGZpbGw9IiNmZmU1MDAiIHRleHQtYW5jaG9yPSJzdGFydCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPk1BUCBrUGE8L3RleHQ+PHRleHQgeD0iMjQ3IiB5PSIyMTYiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiNmZmYiIHRleHQtYW5jaG9yPSJlbmQiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj4xMDE8L3RleHQ+PHJlY3QgeD0iMjU0IiB5PSIxNzgiIHdpZHRoPSI2MCIgaGVpZ2h0PSI1NCIgcng9IjUiIGZpbGw9IiMwYjEwMTgiIHN0cm9rZT0iIzJhNWE5YyIvPjx0ZXh0IHg9IjI1OSIgeT0iMTg3IiBmb250LXNpemU9IjgiIGZpbGw9IiNmZmU1MDAiIHRleHQtYW5jaG9yPSJzdGFydCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPk1PREU8L3RleHQ+PHRleHQgeD0iMzA5IiB5PSIyMTYiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiNmZmYiIHRleHQtYW5jaG9yPSJlbmQiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj4xPC90ZXh0Pjx0ZXh0IHg9IjgiIHk9IjgiIGZvbnQtc2l6ZT0iOCIgZmlsbD0iIzJjZjUzYSIgdGV4dC1hbmNob3I9InN0YXJ0IiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+T05MSU5FPC90ZXh0Pjx0ZXh0IHg9IjgiIHk9IjIwIiBmb250LXNpemU9IjgiIGZpbGw9IiM4YTkzYTYiIHRleHQtYW5jaG9yPSJzdGFydCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPjAwOjAzPC90ZXh0Pjx0ZXh0IHg9IjE4OCIgeT0iODIiIGZvbnQtc2l6ZT0iNDAiIGZpbGw9IiNmZmYiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj42LDg1MDwvdGV4dD48dGV4dCB4PSIzMTciIHk9IjEwMyIgZm9udC1zaXplPSI4IiBmaWxsPSIjOGE5M2E2IiB0ZXh0LWFuY2hvcj0iZW5kIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+UlBNPC90ZXh0Pjx0ZXh0IHg9IjIzMiIgeT0iNTIiIGZvbnQtc2l6ZT0iOCIgZmlsbD0iIzhhOTNhNiIgdGV4dC1hbmNob3I9InN0YXJ0IiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+UEVBSzwvdGV4dD48dGV4dCB4PSIzMTIiIHk9IjUyIiBmb250LXNpemU9IjEyIiBmaWxsPSIjZmZlNTAwIiB0ZXh0LWFuY2hvcj0iZW5kIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+NywyMDA8L3RleHQ+PC9zdmc+" };   // รูปหน้าโฮมของเกจ
document.addEventListener("click", e => {
  const b = e.target.closest("[data-rot]"); if (!b) return;
  const v = b.dataset.rot;
  if (S.link !== "on") return toast("กรุณาเชื่อมต่อเกจก่อน");
  if (v === "x") send("O x");
  else if (v === "ok") { send("O " + ROT.ask); ROT.ask = null; }
  else ROT.ask = +v;
  renderSetSub();
});
function openSet(k) {
  ROT.ask = null; SETT.rot = "กลับหัวหน้าจอ 180°";
  setSub = k; $("#setList").style.display = k ? "none" : "flex"; $("#setOpts").style.display = k && k !== "flash" && k !== "sdfiles" && k !== "logo" && k !== "theme" && k !== "wifi" ? "flex" : "none";
  $("#thPane").style.display = k === "theme" ? "flex" : "none"; if (k === "theme" && typeof thOpen === "function") thOpen();
  $("#fpPane").style.display = k === "flash" ? "flex" : "none"; fpOpen(k === "flash");
  $("#sdPane").style.display = k === "sdfiles" ? "flex" : "none"; if (k === "sdfiles") sdOpen();
  $("#lgPane").style.display = k === "logo" ? "flex" : "none"; lgOpen(k === "logo");
  $("#wlPane").style.display = k === "wifi" ? "flex" : "none"; wlOpen(k === "wifi");
  $("#setOpts")._h = null; if (k) renderSetSub(); updateTitle(); S.dirty = true;
}
const STEPS = { redStart: [500, 3000, null], tC: [1, 60, 150], sR: [100, 3000, 12000], afLean: [.5, 13, 20], afRich: [.5, 8, 13], battLow: [.2, 9, 13] };
function initSettings() {
  $$("[data-set]").forEach(b => b.onclick = () => openSet(b.dataset.set));
  const gt = $("#goTuner");   // หน้าจูนแมพ : เปิดจากเว็บของเกจ -> /tuner (ฝังในเฟิร์มแวร์) ; ในแอป -> tuner.html
  if (gt) gt.onclick = () => { const h = location.hostname; location.href = (/^\d+\.\d+\.\d+\.\d+$/.test(h) && h !== "127.0.0.1") ? "/tuner" : "tuner.html"; };
  const daySync = () => { $("#daySw").classList.toggle("on", !!cfg.day); };
  $("#dayRow").onclick = () => { setDay(!cfg.day); daySync(); $("#setOpts")._h = null; if (setSub === "ui") renderSetSub(); toast(cfg.day ? T("เปิดโหมดกลางวัน (เกจเปลี่ยนตาม)") : T("ปิดโหมดกลางวัน (เกจเปลี่ยนตาม)")); };
  daySync();
  initFlashPane();
  initSdPane();
  initLogoPane();
  initWifiPane();
  const box = $("#setOpts");
  box.addEventListener("click", async e => {
    const t = e.target.closest("[data-sw],[data-seg],[data-st],[data-act]"); if (!t) return;
    if (t.dataset.sw) {
      const k = t.dataset.sw, G = ["rec", "tOn", "sOn", "ecuOn"];
      if (G.includes(k)) { const nv = S.st[k] ? 0 : 1; S.st[k] = nv; send("P " + (k === "ecuOn" ? "ecu" : k) + " " + nv); }
      else if (k === "day") { setDay(!cfg.day); toast(cfg.day ? T("เปิดโหมดกลางวัน (เกจเปลี่ยนตาม)") : T("ปิดโหมดกลางวัน (เกจเปลี่ยนตาม)")); }
      else { cfg[k] = !cfg[k]; saveCfg(); if (k === "wake") wakeKick(); if (k === "gps") { cfg.gps ? gpsKick() : gpsStop(); } }
    } else if (t.dataset.seg) {
      const k = t.dataset.seg, v = +t.dataset.v;
      if (k === "lang") { i18nSet(+v ? "th" : "en"); return; } if (["veh", "spd"].includes(k)) gset(k, v); else { cfg[k] = v; saveCfg(); if (k === "rpmMax") { buildDial(); } }
    } else if (t.dataset.st) {
      const k = t.dataset.st, d = +t.dataset.d, sp = STEPS[k], isG = ["tC", "sR"].includes(k), cur = isG ? (S.st[k] || 0) : cfg[k], mx = sp[2] == null ? cfg.rpmMax : sp[2];
      const nv = clamp(+(cur + d * sp[0]).toFixed(2), sp[1], mx);
      if (isG) gset(k, nv); else { cfg[k] = nv; saveCfg(); if (k === "redStart") buildDial(); }
    } else if (t.dataset.act) {
      const a = t.dataset.act;
      if (a === "fs") { const d = document.documentElement; try { (d.requestFullscreen || d.webkitRequestFullscreen).call(d); } catch (x) {} }
      else if (a === "msave") { send("P ms 1"); toast(T("สั่งเกจเซฟแมพแล้ว")); }
      else if (a === "mclr") { if (await confirmBox(T("ล้างตารางแมพที่เกจบันทึกไว้ทั้งหมด?"), T("ล้างแมพ"))) { gset("mc", 1); toast(T("ล้างแมพแล้ว")); } }
      else if (a === "csvlast") { const v = driveView(); if (v.rows.length) exportCsv(v.rows); else toast(T("ยังไม่มีข้อมูลไล่รถ")); }
      else if (a === "clrsess") { if (await confirmBox(T("ลบการไล่รถที่เก็บไว้ทั้งหมด?"), T("ลบทั้งหมด"))) { LS.del("nat.sess"); DV.viewId = null; toast(T("ลบแล้ว")); } }
      else if (a === "reconn") { cfg.ip = ($("#ipIn").value || "").trim(); saveCfg(); connect(); toast(T("กำลังเชื่อมต่อใหม่…")); }
      else if (a === "touchrst") { if (S.link !== "on") toast(T("ยังไม่ได้เชื่อมต่อเกจ")); else if (await confirmBox(T("กลับไปใช้ค่าทัชหน้าจอเกจจากโรงงาน? (ลบค่าที่ปรับ 5 จุดไว้)"), T("รีเซ็ตทัช"))) { send("C t"); toast(T("สั่งเกจรีเซ็ตทัชแล้ว")); } }
      else if (a === "ecure") { if (S.link === "on") { send("C n"); toast(T("สั่งต่อ ECU ใหม่")); } else toast(T("ยังไม่ได้เชื่อมต่อเกจ")); }
      else if (a === "testal") { const o = { s: 3, rpm: 9500, tps: 70, eot: 118, bat: 13, lt: 1, st: 1, md: 1, ta: 1, sa: 1, bn: 0, af: 13, o2: .5, spk: 20, inj: 3, duty: 10, tv: 3 }; alertCheck(o, nowMs()); setTimeout(() => { $("#alertbar").innerHTML = ""; $("#alertbar").style.display = "none"; AL.act = {}; }, 2500); }
    }
    $("#setOpts")._h = null; renderSetSub(); S.dirty = true;
  });
  box.addEventListener("change", e => { const r = e.target.dataset.rng; if (r) gset(r, +e.target.value); });
  window.onStatus = () => { if (S.page === "settings" && setSub === "flash" && !FP.t) fpPoll(); if (S.page === "settings" && setSub && !(document.activeElement && document.activeElement.tagName === "INPUT")) renderSetSub(); S.dirty = true; };
}

/* ============================================================
   การนำทาง + วาดหน้าจอ
   ============================================================ */
const TITLES = { home: "", rpages: T("หน)NATHTML"
R"NATHTML(้า R0 – R12 (เหมือนบนเกจ)"), afmap: T("ตารางเก็บค่า AF รายละเอียด"), dtc: T("DTC และสถานะเซ็นเซอร์"), sensors: T("Sensors และข้อมูลเครื่อง"), gps: "GPS", lap: "จับเวลาแดร็ก 5 รอบ", drive: T("ไล่รถตามมอก & วิเคราะห์อาการ"), settings: T("ตั้งค่าต่างๆ") };
function updateTitle() { $("#ttl").textContent = S.page === "settings" && setSub ? SETT[setSub] : TITLES[S.page]; }
function go(p) {
  if (p !== S.page) setFs(false, true);
  if (p === S.page && p === "settings" && setSub) { openSet(null); return; }
  S.page = p; document.body.dataset.page = p;
  $$(".view").forEach(v => v.classList.toggle("on", v.id === "v-" + p));
  $$("#nav .nb").forEach(b => b.classList.toggle("on", b.dataset.go === p));
  if (p === "settings") openSet(null);
  updateTitle();
  if (p === "afmap") { buildAfTableIfNeeded(); setAfTab(AFS.tab); send("Q m"); }
  if (p === "dtc") send("Q d");
  if (p === "rpages") setRTab(RP.tab);
  if (p === "gps") gpsSeenNew();
  S.dirty = true; setTimeout(() => { S.dirty = true; }, 60);
}
function render() {
  const now = new Date(); put("clock", pad2(now.getHours()) + ":" + pad2(now.getMinutes()));
  const lapDg = lapTick();                       // บันทึกผลแม้อยู่หน้าอื่น
  switch (S.page) {
    case "home": renderHome(); break;
    case "rpages": renderRpages(); break;
    case "lap": renderLap(lapDg); break;
    case "afmap": renderAf(); break;
    case "dtc": renderDtc(); break;
    case "sensors": renderSensors(); break;
    case "gps": renderGps(); break;
    case "drive": renderDrive(); break;
  }
  if (S.page !== "dtc") renderDtcList();
  if (S.page !== "home") renderHomeStatusOnly();
}
function renderHomeStatusOnly() { /* ป้ายตัวเลข DTC ถูกอัปเดตใน renderDtcList */ }
let lastR = 0;
function loop(t) { requestAnimationFrame(loop); if (t - lastR < 45) return; if (!S.dirty && t - lastR < 400) return; lastR = t; S.dirty = false; try { render(); } catch (e) { console.error(e); } }

/* ---------- แตะ 2 ครั้ง = เต็มจอ (Home / เกจ R / AF Map / GPS / ไล่รถ) : ซ่อนแถบบนกับเมนูล่าง ; แตะ 2 ครั้งอีกที = กลับ ---------- */
const FS_PAGES = ["home", "rpages", "afmap", "gps", "drive"];
function setFs(on, quiet) {
  on = !!on; if (document.body.classList.contains("fs") === on) return;
  document.body.classList.toggle("fs", on);
  try {
    const d = document.documentElement;
    if (on && (d.requestFullscreen || d.webkitRequestFullscreen)) { const r = (d.requestFullscreen || d.webkitRequestFullscreen).call(d); if (r && r.catch) r.catch(() => {}); }
    else if (!on && (document.fullscreenElement || document.webkitFullscreenElement)) { const r = (document.exitFullscreen || document.webkitExitFullscreen).call(document); if (r && r.catch) r.catch(() => {}); }
  } catch (e) {}
  if (!quiet) toast(on ? T("เต็มจอ — แตะ 2 ครั้งเพื่อกลับ") : T("ออกจากเต็มจอ"), 1600);
  layout(); S.dirty = true; setTimeout(() => { S.dirty = true; }, 80);
}
function initFullscreen() {
  let last = null;
  $("#views").addEventListener("pointerdown", e => {
    if (!FS_PAGES.includes(S.page) || e.target.closest("button,input,select,label,.sw,.seg,.chip,.opts")) { last = null; return; }
    const t = performance.now();
    if (last && t - last.t < 380 && Math.hypot(e.clientX - last.x, e.clientY - last.y) < 50) { last = null; setFs(!document.body.classList.contains("fs")); }
    else last = { t, x: e.clientX, y: e.clientY };
  });
  document.addEventListener("fullscreenchange", () => { if (!document.fullscreenElement && document.body.classList.contains("fs")) setFs(false, true); });
}

/* ---------- เริ่มระบบ ---------- */
injectIcons(document);
layout();
buildDial(); initAf(); initDtc(); initDrive(); initRpages(); initLap(); initSettings(); initGps(); initFullscreen();
$$("[data-go]").forEach(b => b.onclick = () => go(b.dataset.go));
$("#btnBack").onclick = () => { if (S.page === "settings" && setSub) openSet(null); else go("home"); };
window.onRelayout = () => { S.dirty = true; setTimeout(() => { S.dirty = true; }, 80); };
go(QS.get("page") || "home");
if (QS.get("sub")) setTimeout(() => { go("settings"); openSet(QS.get("sub")); }, 0);   // รอให้ไฟล์ js ที่โหลดทีหลังประกาศตัวแปรครบก่อน
if (QS.get("tab") && S.page === "afmap") setAfTab(QS.get("tab"));
if (QS.get("dv")) setDvTab(QS.get("dv"));
if (QS.get("dt")) setDtTab(QS.get("dt"));
i18nBoot(); connect(); wakeKick(); gpsKick();
requestAnimationFrame(loop);
window.NAT = { S, cfg, go, onMsg };

/* ============================================================
   แฟลช ECU ผ่าน Wi-Fi — อยู่ในหน้าตั้งค่าของแอป (ไม่เด้งออกเบราว์เซอร์)
   คุยกับเกจที่ http://<ip>/flash/*  (status / info / upload / start / abort / ack)
   ============================================================ */
const FP = { info: null, st: null, busy: false, t: null, lastPhase: "", lastMsg: "" };
const fpBase = () => "http://" + host();
const fpAct = s => !!s && ["prep", "erase", "write", "finish"].includes(s.phase);
const fpHex = (v, n) => "0x" + Number(v).toString(16).toUpperCase().padStart(n || 4, "0");
const fpMs = ms => { ms = Math.max(0, Math.round(ms / 1000)); return pad2(Math.floor(ms / 60)) + ":" + pad2(ms % 60); };
async function fpJson(path, opt) {
  const ac = new AbortController(), t = setTimeout(() => ac.abort(), 5000);
  try { const r = await fetch(fpBase() + path, Object.assign({ signal: ac.signal }, opt || {})); return await r.json(); } finally { clearTimeout(t); }
}
function fpLog(t) { const l = $("#fpLog"); if (!l) return; l.textContent += new Date().toTimeString().slice(0, 8) + "  " + t + "\n"; l.scrollTop = l.scrollHeight; }
function fpUpd() {
  const act = fpAct(FP.st), i = FP.info, ok = !!(i && i.loaded && i.blocks > 0 && i.ok !== 0);
  const arm = FP.st ? (FP.st.arm | 0) : 0;
  $("#fpGo").disabled = !(ok && !act && !FP.busy && arm !== 1);
  $("#fpDry").disabled = !(ok && !act && !FP.busy && arm !== 1 && arm !== 2);
  $("#fpArm").disabled = !(ok && !act && !FP.busy && arm === 0);
  $("#fpClear").disabled = !(i && i.loaded && !act && !FP.busy && arm !== 1 && arm !== 2);
  const am = $("#fpArmMsg"); am.style.display = arm ? "" : "none";
  am.textContent = arm === 1 ? T("กำลังเตรียม ECU…") : arm === 2 ? T("ECU พร้อมแล้ว (เตรียมไว้ ") + FP.st.armSec + T(" วิ) — กด \"เริ่มแฟลชจริง\" ได้เลย ; ข้อมูลสดบนเกจหยุดชั่วคราว") : arm === 3 ? (FP.st.msg || T("เตรียมไม่สำเร็จ — ปิดกุญแจ 10 วิ แล้วเปิดใหม่")) : "";
  $("#fpUp").style.opacity = $("#fpGoCard").style.opacity = act ? .45 : 1;
}
function fpName(i) { try { const f = JSON.parse(localStorage.getItem("nat.flashFile") || "null"); if (f && f.size === i.size && f.crc === i.crc) return f.name + " · "; } catch (e) {} return ""; }
function fpShowInfo(i) {
  FP.info = i; const ok = i && i.loaded;
  $("#fpFile").textContent = ok ? T("ไฟล์ในเกจ: ") + fpName(i) + i.size.toLocaleString("en-US") + T(" ไบต์") + ((i.fid && i.fid !== "--") ? " · " + i.fid : "") : T("ยังไม่มีไฟล์ในเกจ");
  fpUpd();
}
async function fpCalc() { try { fpShowInfo(await fpJson("/flash/info")); } catch (e) { $("#fpUpMsg").textContent = T("เชื่อมต่อเกจไม่ได้"); } }
function fpRender(s) {
  FP.st = s; const act = fpAct(s), fin = ["done", "error", "abort"].includes(s.phase);
  $("#fpTop").textContent = (s.online ? T("ECU ออนไลน์") : T("ECU ไม่ได้ต่อ")) + " · ID " + s.ecuId + T(" · แบต ") + (s.bat > 0 ? s.bat.toFixed(1) + " V" : "--") + " · " + (s.dry && act ? T("โหมดซ้อม") : T("เกจพร้อม"));
  const ph = $("#fpPhase"); ph.textContent = s.phase.toUpperCase() + (s.dry && s.phase !== "idle" ? " (DRY)" : ""); ph.className = "fpchip " + s.phase;
  $("#fpPct").textContent = s.pct; $("#fpFill").style.width = s.pct + "%";
  $("#fpBlk").textContent = s.blocks ? s.done + " / " + s.blocks : "--";
  $("#fpAddr").textContent = s.cur ? fpHex(s.cur, 5) : "--";
  const eta = s.done > 3 && s.blocks > s.done ? (s.ms / s.done) * (s.blocks - s.done) : 0;
  $("#fpTime").textContent = (act || fin) ? fpMs(s.ms) + (act && s.phase === "write" && eta ? T("  /  เหลือ ~") + fpMs(eta) : "") : "--";
  $("#fpRetry").textContent = s.retry; $("#fpSt").textContent = s.ecuSt === 255)NATHTML"
R"NATHTML( ? "--" : fpHex(s.ecuSt, 2);
  const m = $("#fpMsg"); m.textContent = FW(s.msg) || (act ? "…" : T("พร้อม")); m.className = "fpmsg" + (s.phase === "error" || s.phase === "abort" ? " err" : s.phase === "done" ? " okk" : "");
  $("#fpAbort").classList.toggle("hide", !(act && s.phase === "prep")); $("#fpAck").classList.toggle("hide", !fin);
  if (s.phase !== FP.lastPhase) { fpLog("[" + s.phase + "] " + FW(s.msg)); FP.lastPhase = s.phase; FP.lastMsg = s.msg; if (s.phase === "idle" || fin) fpCalc(); }
  else if (s.msg !== FP.lastMsg && act) { FP.lastMsg = s.msg; fpLog(FW(s.msg)); }
  if (s.loaded && !FP.info) fpShowInfo({ loaded: 1, ok: 1, size: s.size, blocks: s.blocks, fid: s.fid });
  fpUpd();
}
async function fpPoll() {
  clearTimeout(FP.t); const pane = $("#fpPane"); if (!pane || pane.style.display === "none" || S.page !== "settings") { FP.t = 0; return; }   // ออกจากหน้านี้แล้ว หยุดถาม
  let act = false;
  try { const s = await fpJson("/flash/status"); fpRender(s); act = fpAct(s); }
  catch (e) { $("#fpTop").textContent = T("เชื่อมต่อเกจไม่ได้ — ต่อ Wi-Fi NAT-GAUGE แล้วหน้านี้จะต่อให้เอง"); }
  FP.t = setTimeout(fpPoll, (act || (FP.st && FP.st.arm)) ? 700 : 1500);
}
function fpOpen(on) { if (on) { FP.info = null; fpUpd(); fpCalc(); fpPoll(); } else clearTimeout(FP.t); }
async function fpStart(dry) {
  FP.busy = true; fpUpd(); $("#fpErr").classList.add("hide");
  try {
    const r = await fpJson("/flash/start", { method: "POST", headers: { "Content-Type": "application/x-www-form-urlencoded" }, body: "confirm=FLASH&dry=" + (dry ? 1 : 0) });
    if (!r.ok) { $("#fpErr").textContent = T("เริ่มไม่ได้: ") + FW(r.err); $("#fpErr").classList.remove("hide"); } else fpLog(dry ? T("เริ่มซ้อม (ไม่ส่งเข้า ECU)") : T("เริ่มแฟลชจริง"));
  } catch (e) { $("#fpErr").textContent = T("เชื่อมต่อเกจไม่ได้"); $("#fpErr").classList.remove("hide"); }
  FP.busy = false; fpPoll();
}
function fpUpload(f) {
  if (!f) return;
  if (f.size > 524288) { $("#fpUpMsg").textContent = T("ไฟล์ใหญ่เกิน 512 KB"); return; }
  $("#fpLbl").textContent = f.name + "  (" + f.size.toLocaleString("en-US") + T(" ไบต์)");
  const fd = new FormData(); fd.append("file", f, "flash.bin");
  const x = new XMLHttpRequest(); x.open("POST", fpBase() + "/flash/upload");
  $("#fpUpBar").classList.remove("hide"); $("#fpUpFill").style.width = "0";
  x.upload.onprogress = e => { if (e.lengthComputable) $("#fpUpFill").style.width = (e.loaded * 100 / e.total) + "%"; };
  x.onload = async () => { let r = {}; try { r = JSON.parse(x.responseText); } catch (e) {}
    $("#fpUpMsg").textContent = r.ok ? T("อัปโหลดสำเร็จ") : T("อัปโหลดไม่สำเร็จ: ") + (FW(r.err) || x.status); if (r.ok) { fpLog(T("อัปโหลดไฟล์ ") + f.name); try { const i = await fpJson("/flash/info"); localStorage.setItem("nat.flashFile", JSON.stringify({ name: f.name, size: i.size, crc: i.crc })); } catch (e) {} await fpCalc(); } };
  x.onerror = () => { $("#fpUpMsg").textContent = T("เชื่อมต่อเกจไม่ได้ / การเชื่อมต่อขาดระหว่างอัปโหลด"); };
  $("#fpUpMsg").textContent = T("กำลังอัปโหลด…"); x.send(fd);
}
async function fpClear() {
  if (!(await confirmBox(T("ล้างไฟล์ที่อยู่ในเกจ? ต้องอัปโหลดใหม่ก่อนแฟลชครั้งต่อไป"), T("ล้างไฟล์")))) return;
  FP.busy = true; fpUpd();
  try {
    await fpJson("/flash/delete", { method: "POST" });
    const i = await fpJson("/flash/info"); fpShowInfo(i);
    if (!i.loaded) { localStorage.removeItem("nat.flashFile"); $("#fpLbl").textContent = T("แตะเพื่อเลือกไฟล์ .bin จากมือถือ"); $("#fpUpBar").classList.add("hide"); fpLog(T("ล้างไฟล์ในเกจแล้ว")); }
    $("#fpUpMsg").textContent = i.loaded ? T("ล้างไฟล์ไม่สำเร็จ") : T("ล้างไฟล์ในเกจแล้ว");
  } catch (e) { $("#fpUpMsg").textContent = T("เชื่อมต่อเกจไม่ได้"); }
  FP.busy = false; fpPoll();
}
async function fpArm() {
  if (!(await confirmBox(T("เตรียม ECU ล่วงหน้า? ECU จะเข้าโหมดโปรแกรมและข้อมูลสดบนเกจหยุด ต้องกด 'เริ่มแฟลชจริง' ต่อภายใน ~90 วินาที (ถ้าไม่ได้แฟลชต้องปิดกุญแจ 10 วินาทีแล้วเปิดใหม่)"), T("เตรียมเลย")))) return;
  FP.busy = true; fpUpd(); $("#fpErr").classList.add("hide");
  try {
    const r = await fpJson("/flash/arm", { method: "POST" });
    if (!r.ok) { $("#fpErr").textContent = T("เตรียมไม่ได้: ") + FW(r.err); $("#fpErr").classList.remove("hide"); } else fpLog(T("เตรียม ECU ล่วงหน้า"));
  } catch (e) { $("#fpErr").textContent = T("เชื่อมต่อเกจไม่ได้"); $("#fpErr").classList.remove("hide"); }
  FP.busy = false; fpPoll();
}
function initFlashPane() {
  $("#fpArm").onclick = fpArm;
  $("#fpClear").onclick = fpClear;
  $("#fpFileIn").onchange = e => { fpUpload(e.target.files[0]); e.target.value = ""; };
  $("#fpGo").onclick = () => fpStart(false); $("#fpDry").onclick = () => fpStart(true);
  $("#fpAbort").onclick = async () => { try { await fpJson("/flash/abort", { method: "POST" }); fpLog(T("ขอยกเลิก")); } catch (e) {} };
  $("#fpAck").onclick = async () => { try { await fpJson("/flash/ack", { method: "POST" }); } catch (e) {} fpPoll(); };
}

/* ============================================================
   การ์ด SD ของเกจ : เก็บไฟล์ .bin ของแฟลช ECU (อัปโหลดจากมือถือ) แล้วเลือกคัดลอกเข้าเกจเพื่อแฟลช
   คุยกับเกจที่ http://<ip>/sd/*  (list / upload / load / delete / rename)  — ไฟล์แฟลชเดิมของหน้านี้ (fp*) ใช้ต่อได้ตามปกติ
   ============================================================ */
const SD = { busy: false, files: [], loaded: "", dir: "", dirs: [] };        // dir = โฟลเดอร์ที่เปิดอยู่ ("" = หน้าแรกของการ์ด)
const sdPath = n => SD.dir ? SD.dir + "/" + n : n;
const sdSize = b => b < 1024 ? b + " B" : Math.round(b / 1024).toLocaleString("en-US") + " KB";
const sdMsg = (t, bad) => { const m = $("#sdMsg"); if (!m) return; m.textContent = t || ""; m.style.color = bad ? "#ff6b7a" : ""; };
const sdBusy = on => { SD.busy = on; ["#sdRefresh", "#sdNewDir", "#sdDirBtn", "#sdFileIn"].forEach(s => { const e = $(s); if (e) e.disabled = on; }); $$("#sdList button").forEach(b => b.disabled = on); };
async function sdPost(path, body) {
  const ac = new AbortController(), t = setTimeout(() => ac.abort(), 15000);          // เกจอาจใช้เวลาอ่านการ์ดครึ่งวินาที
  try {
    const r = await fetch(fpBase() + path, { method: "POST", signal: ac.signal, headers: { "Content-Type": "application/x-www-form-urlencoded" }, body });
    return await r.json();
  } finally { clearTimeout(t); }
}
const sdEnc = o => Object.keys(o).map(k => encodeURIComponent(k) + "=" + encodeURIComponent(o[k])).join("&");
function sdRender(d) {
  const chip = $("#sdChip"), list = $("#sdList"); list.textContent = "";
  if (!d || !d.ok) {
    chip.textContent = "NO SD"; chip.className = "fpchip error"; $("#sdFill").style.width = "0";
    $("#sdInfo").textContent = d && d.err ? FW(d.err) : T("เชื่อมต่อเกจไม่ได้");
    return;
  }
  const used = Math.max(0, d.total - d.free);
  chip.textContent = "SD OK"; chip.className = "fpchip done";
  $("#sdFill").style.width = (d.total ? Math.min(100, used * 100 / d.total) : 0) + "%";
  $("#sdInfo").textContent = T("ใช้ ") + (used / 1024).toFixed(1) + " / " + Math.round(d.total / 1024) + " MB · " + d.files.length + T(" ไฟล์ .bin");
  SD.files = d.files;
  const mkRow = (title, sub, cur, buttons) => {
    const row = document.createElement("div"); row.className = "sdrow" + (cur ? " cur" : "");
    const n = document.createElement("div"); n.className = "sdn"; n.textContent = title;
    const s = document.createElement("div"); s.className = "sds"; s.textContent = sub;
    const bt = document.createElement("div"); bt.className = "fpbtns";
    buttons.forEach(a => { const b = document.createElement("button"); b.className = a[1]; b.textContent = a[0]; b.onclick = a[2]; bt.appendChild(b); });
    row.append(n, s, bt); list.appendChild(row);
  };
  if (d.dirs && !SD.dir) SD.dirs = d.dirs;
  if (SD.dir) mkRow("📂 " + sdLabel(SD.dir), T("ไฟล์ที่เพิ่มตอนนี้จะเก็บในโฟลเดอร์นี้"), false, [[T("◀ กลับ"), "btn", () => sdGo("")]]);
  const dirs = (d.dirs || []).slice().sort((a, b) => (a.l || a.n).localeCompare(b.l || b.n));
  dirs.forEach(x => mkRow("📁 " + (x.l || x.n), T("โฟลเดอร์"), false)NATHTML"
R"NATHTML(, [[T("เปิด"), "btn", () => sdGo(x.n)], [T("เปลี่ยนชื่อ"), "btn ghost", () => sdRenDir(x.n)], [T("ลบโฟลเดอร์"), "btn red", () => sdRmDir(x.n)]]));
  d.files.forEach(f => {
    const p = sdPath(f.n), cur = p === SD.loaded;
    mkRow(f.l || f.n, (f.l ? f.n + "  ·  " : "") + sdSize(f.s) + (cur ? T("  ·  อยู่ในเกจแล้ว") : ""), cur,
      [["load", T("เลือกแฟลช"), "btn"], ["ren", T("เปลี่ยนชื่อ"), "btn ghost"], ["del", T("ลบ"), "btn red"]].map(a => [a[1], a[2], () => sdAct(a[0], p)]));
  });
  if (!d.files.length && !dirs.length) { const e = document.createElement("div"); e.className = "fpsub"; e.textContent = T("ยังไม่มีไฟล์ .bin ในการ์ด"); list.appendChild(e); }
}
function sdGo(dir) { if (SD.busy) return; SD.dir = dir; sdMsg(""); sdRefresh(); }
const sdLabel = n => { const x = SD.dirs.find(d => d.n === n); return (x && x.l) || n; };
async function sdDirOp(path, args, okText, failText) {
  sdBusy(true);
  try { const r = await sdPost(path, sdEnc(args)); sdMsg(r.ok ? okText : failText + FW(r.err), !r.ok); }
  catch (e) { sdMsg(T("เชื่อมต่อเกจไม่ได้"), true); }
  sdBusy(false); sdRefresh();
}
function sdNewDir() {
  if (SD.busy) return;
  const dir = (window.prompt(T("ชื่อโฟลเดอร์ใหม่ (ภาษาไทย/อังกฤษได้)"), "") || "").trim();
  if (dir) { SD.dir = ""; sdDirOp("/sd/mkdir", { dir }, T("สร้างโฟลเดอร์แล้ว"), T("สร้างโฟลเดอร์ไม่สำเร็จ: ")); }
}
function sdRenDir(dir) {
  if (SD.busy) return;
  const cur = sdLabel(dir), label = (window.prompt(T("ชื่อโฟลเดอร์ (ภาษาไทย/อังกฤษได้)"), cur) || "").trim();
  if (label && label !== cur) sdDirOp("/sd/labeldir", { dir, label }, T("เปลี่ยนชื่อเป็น ") + label, T("เปลี่ยนชื่อไม่สำเร็จ: "));
}
async function sdRmDir(dir) {
  if (SD.busy) return;
  let n; sdBusy(true);
  try { n = (await fpJson("/sd/list?" + sdEnc({ dir }))).files.length; } catch (e) { sdBusy(false); return sdMsg(T("เชื่อมต่อเกจไม่ได้"), true); }
  sdBusy(false);
  if (!(await confirmBox(T("ลบโฟลเดอร์ ") + sdLabel(dir) + T(" และไฟล์ทั้งหมดข้างใน? กู้คืนไม่ได้ (ไฟล์ .bin: ") + n + ")", T("ลบ")))) return;
  sdDirOp("/sd/rmdir", { dir, all: 1 }, T("ลบแล้ว"), T("ลบไม่สำเร็จ: "));
}
async function sdRefresh() {
  if (SD.busy || fpAct(FP.st)) return;                                                  // แฟลชอยู่ไม่แตะการ์ด (เกจปฏิเสธอยู่แล้ว)
  sdBusy(true); $("#sdInfo").textContent = T("กำลังอ่านการ์ด…");
  try {
    let d = await fpJson("/sd/list" + (SD.dir ? "?" + sdEnc({ dir: SD.dir }) : ""));
    if (SD.dir && d.err === "FOLDER NOT FOUND") { SD.dir = ""; d = await fpJson("/sd/list"); }
    sdRender(d);
  } catch (e) { sdRender(null); }
  sdBusy(false);
}
function sdOpen() { if (!$("#sdCard")) return; sdMsg(""); sdRefresh(); }
async function sdAct(a, name) {
  if (SD.busy) return; sdMsg("");
  try {
    if (a === "load") {
      if (!(await confirmBox(T("คัดลอก ") + name + T(" เข้าเกจ? ไฟล์แฟลชเดิมในเกจจะถูกแทนที่ (ยังไม่แฟลชจนกว่าจะกดเริ่มแฟลช)"), T("คัดลอก")))) return;
      sdBusy(true); sdMsg(T("กำลังคัดลอกเข้าเกจ…"));
      const r = await sdPost("/sd/load", sdEnc({ name }));
      if (r.ok) { SD.loaded = name; sdMsg(T("คัดลอกแล้ว — ใช้ขั้นตอน \"2 · เริ่มแฟลช\" ด้านล่าง (ซ้อมก่อนได้)")); fpLog(T("โหลดจาก SD: ") + name); await fpCalc(); }
      else sdMsg(T("คัดลอกไม่สำเร็จ: ") + FW(r.err), true);
    } else if (a === "del") {
      if (!(await confirmBox(T("ลบ ") + name + T(" ออกจากการ์ด SD? กู้คืนไม่ได้"), T("ลบ")))) return;
      sdBusy(true);
      const r = await sdPost("/sd/delete", sdEnc({ name }));
      sdMsg(r.ok ? T("ลบแล้ว") : T("ลบไม่สำเร็จ: ") + FW(r.err), !r.ok);
    } else if (a === "ren") {
      const cur = (SD.files.find(x => sdPath(x.n) === name) || {}).l || name.replace(/^.*\//, "").replace(/\.bin$/i, "");
      const to = (window.prompt(T("ชื่อใหม่ (ภาษาไทย/อังกฤษได้ ไม่เกิน 55 ตัวอักษร)"), cur) || "").trim();
      if (!to || to === cur) return;
      sdBusy(true);
      const r = await sdPost("/sd/rename", sdEnc({ from: name, to }));
      if (r.ok) { if (SD.loaded === name) SD.loaded = sdPath(r.name); sdMsg(T("เปลี่ยนชื่อเป็น ") + r.name); } else sdMsg(T("เปลี่ยนชื่อไม่สำเร็จ: ") + FW(r.err), true);
    }
  } catch (e) { sdMsg(T("เชื่อมต่อเกจไม่ได้"), true); }
  sdBusy(false); sdRefresh();
}
function sdUploadOne(f, label, dir) {                       // ส่ง 1 ไฟล์ ; คืน { ok, name } หรือ { ok:0, err, lost }
  return new Promise(done => {
    if (f.size > 524288) return done({ ok: 0, err: T("ไฟล์ใหญ่เกิน 512 KB") });
    if (f.size === 0) return done({ ok: 0, err: T("ไฟล์ว่าง") });
    const fd = new FormData(); fd.append("file", f, f.name);
    const x = new XMLHttpRequest(); x.open("POST", fpBase() + "/sd/upload" + (dir ? "?" + sdEnc({ dir }) : ""));
    x.timeout = 30000;
    $("#sdUpFill").style.width = "0";
    x.upload.onprogress = e => { if (e.lengthComputable) $("#sdUpFill").style.width = (e.loaded * 100 / e.total) + "%"; };
    x.onload = () => {
      let r = {}; try { r = JSON.parse(x.responseText); } catch (e) {}
      done(r.ok ? r : { ok: 0, err: FW(r.err) || x.status });
    };
    x.onerror = x.ontimeout = () => done({ ok: 0, lost: true, err: T("เชื่อมต่อเกจไม่ได้ / การเชื่อมต่อขาดระหว่างอัปโหลด") });
    sdMsg(T("กำลังอัปโหลดลงการ์ด SD…") + " " + label); x.send(fd);
  });
}
async function sdUpload(files, dir = SD.dir) {                        // ทีละไฟล์ตามลำดับ (เกจรับได้ครั้งละไฟล์)
  if (!files.length || SD.busy) return;
  sdBusy(true); $("#sdFileIn").disabled = true; $("#sdUpBar").classList.remove("hide");
  let good = 0; const bad = [];
  for (let i = 0; i < files.length; i++) {
    const f = files[i], r = await sdUploadOne(f, (i + 1) + "/" + files.length + " · " + f.name, dir);
    if (r.ok) { good++; continue; }
    bad.push(f.name + " (" + r.err + ")");
    if (r.lost) { files.slice(i + 1).forEach(x => bad.push(x.name)); break; }   // การเชื่อมต่อขาด : ไม่ส่งต่อ
  }
  $("#sdUpBar").classList.add("hide"); $("#sdFileIn").disabled = false; sdBusy(false);
  sdMsg(T("เก็บลงการ์ดสำเร็จ ") + good + "/" + files.length + (bad.length ? " · " + T("ไม่สำเร็จ: ") + bad.join(", ") : ""), bad.length > 0);
  sdRefresh();
}
async function sdUploadFolder(name, bins) {          // สร้าง (หรือใช้ต่อ) โฟลเดอร์ชื่อเดียวกัน แล้วอัปโหลดเข้าไป
  if (SD.busy) return;
  sdBusy(true); let r;
  try { r = await sdPost("/sd/mkdir", sdEnc({ dir: name, reuse: 1 })); } catch (e) { sdBusy(false); return sdMsg(T("เชื่อมต่อเกจไม่ได้"), true); }
  sdBusy(false);
  if (!r.ok) return sdMsg(T("สร้างโฟลเดอร์ไม่สำเร็จ: ") + FW(r.err), true);
  SD.dir = r.name; SD.dirs = SD.dirs.filter(d => d.n !== r.name).concat({ n: r.name, l: name }); sdUpload(bins, r.name);
}
function initSdPane() {
  if (!$("#sdCard")) return;
  $("#sdFileIn").onchange = e => { sdUpload(Array.from(e.target.files)); e.target.value = ""; };
  $("#sdRefresh").onclick = sdRefresh;
  $("#sdNewDir").onclick = sdNewDir;
  const di = $("#sdDirIn");
  if (!("webkitdirectory" in di) || matchMedia("(pointer:coarse)").matches) $("#sdDirBtn").classList.add("hide");   // มือถือส่วนใหญ่เลือกทั้งโฟลเดอร์ไม่ได้
  $("#sdDirBtn").onclick = () => di.click();
  di.onchange = e => {                                  // ทั้งโฟลเดอร์ : สร้างโฟลเดอร์ชื่อเดียวกันบนการ์ด (ไฟล์ในโฟลเดอร์ย่อยรวมมาด้วย)
    const all = Array.from(e.target.files), bins = all.filter(f => /\.bin$/i.test(f.name));
    e.target.value = "";
    if (!bins.length) return sdMsg(T("โฟลเดอร์นี้ไม่มีไฟล์ .bin"), true);
    sdUploadFolder(bins[0].webkitRelativePath.split("/")[0], bins);
  };
}

/* ============================================================
   เปลี่ยนโลโก้หน้าบูตของเกจผ่านมือถือ — อยู่ในหน้าตั้งค่าของแอป
   มือถือย่อ/ครอปรูปเป็นขนาดจอเกจ (ค่าจริงอ่านจาก /logo/status, ปกติ 320x240) แปลงเป็น RGB565 ในเบราว์เซอร์
   แล้วส่งไปที่ http://<ip>/logo/upload ; เกจเก็บใน flash และแสดงตอนเปิดเครื่อง
   คุยกับเกจที่ /logo/*  (status / raw / upload / show / reset)
   หมายเหตุ: ไฟล์นี้ถูกรวมหลัง 03-pages.js ที่เรียก initLogoPane() ตอนโหลด -> initLogoPane ห้ามแตะตัวแปร const ระดับบนสุดของไฟล์นี้
   ========================================)NATHTML"
R"NATHTML(==================== */
const LG = { W: 320, H: 240, fit: "cover", dither: true, img: null, bytes: null, st: null, busy: false, name: "" };
function lgMsg(t) { const m = $("#lgMsg"); if (m) m.textContent = t || ""; }
function lgUpd() { const b = $("#lgSend"); if (b) b.disabled = !(LG.bytes && !LG.busy); }

// RGB565 (ไบต์ต่ำก่อน) -> วาดลง canvas
function lgDraw565(cv, u8, W, H) {
  cv.width = W; cv.height = H;
  const c = cv.getContext("2d"), id = c.createImageData(W, H), d = id.data;
  for (let i = 0, n = W * H; i < n; i++) {
    const v = u8[2 * i] | (u8[2 * i + 1] << 8), r = (v >> 11) & 31, g = (v >> 5) & 63, b = v & 31;
    d[4 * i] = (r << 3) | (r >> 2); d[4 * i + 1] = (g << 2) | (g >> 4); d[4 * i + 2] = (b << 3) | (b >> 2); d[4 * i + 3] = 255;
  }
  c.putImageData(id, 0, 0);
}

// canvas RGBA -> RGB565 (ปัดค่าใกล้สุด + Floyd-Steinberg แบบสลับทิศ ถ้าเปิด dither) คืนไบต์ที่จะส่งให้เกจ
function lgQuant(rgba, W, H, dither) {
  const out = new Uint8Array(W * H * 2), e = new Float32Array(W * H * 3), mx = [31, 63, 31];
  for (let i = 0; i < W * H; i++) { e[3 * i] = rgba[4 * i]; e[3 * i + 1] = rgba[4 * i + 1]; e[3 * i + 2] = rgba[4 * i + 2]; }
  const code = [0, 0, 0];
  for (let y = 0; y < H; y++) {
    const ltr = !dither || (y & 1) === 0, x0 = ltr ? 0 : W - 1, x1 = ltr ? W : -1, st = ltr ? 1 : -1;
    for (let x = x0; x !== x1; x += st) {
      const p = (y * W + x) * 3;
      for (let k = 0; k < 3; k++) {
        const v = Math.min(255, Math.max(0, e[p + k])), q = Math.round(v * mx[k] / 255); code[k] = q;
        const back = k === 1 ? (q << 2) | (q >> 4) : (q << 3) | (q >> 2), err = v - back;
        if (dither) {
          if (x + st >= 0 && x + st < W) e[p + 3 * st + k] += err * 7 / 16;
          if (y + 1 < H) {
            if (x - st >= 0 && x - st < W) e[p + 3 * W - 3 * st + k] += err * 3 / 16;
            e[p + 3 * W + k] += err * 5 / 16;
            if (x + st >= 0 && x + st < W) e[p + 3 * W + 3 * st + k] += err * 1 / 16;
          }
        }
      }
      const v565 = (code[0] << 11) | (code[1] << 5) | code[2], o = (y * W + x) * 2;
      out[o] = v565 & 255; out[o + 1] = v565 >> 8;
    }
  }
  return out;
}

// วางรูปลงพื้นดำขนาดจอเกจตามโหมด (cover = เต็มจอครอปส่วนเกิน, contain = เห็นครบมีขอบดำ, stretch = ยืดเต็ม) แล้วแปลง
function lgRender() {
  if (!LG.img) return;
  const W = LG.W, H = LG.H, iw = LG.img.naturalWidth || LG.img.width, ih = LG.img.naturalHeight || LG.img.height;
  const cv = document.createElement("canvas"); cv.width = W; cv.height = H;
  const c = cv.getContext("2d"); c.fillStyle = "#000"; c.fillRect(0, 0, W, H);
  c.imageSmoothingEnabled = true; c.imageSmoothingQuality = "high";
  let dw = W, dh = H;
  if (LG.fit !== "stretch") { const s = (LG.fit === "cover" ? Math.max : Math.min)(W / iw, H / ih); dw = iw * s; dh = ih * s; }
  c.drawImage(LG.img, (W - dw) / 2, (H - dh) / 2, dw, dh);
  LG.bytes = lgQuant(c.getImageData(0, 0, W, H).data, W, H, LG.dither);
  const pv = $("#lgPrev"); pv.classList.remove("hide"); lgDraw565(pv, LG.bytes, W, H);   // โชว์ผลหลังลดเหลือ 16 บิตแล้ว = ตรงกับที่จะเห็นบนจอเกจ
  lgUpd();
}

function lgPick(f) {
  if (!f) return;
  if (!/^image\//.test(f.type) && !/\.(jpe?g|png|gif|webp|bmp|heic|heif)$/i.test(f.name)) { lgMsg(T("ไฟล์นี้ไม่ใช่รูปภาพ")); return; }
  lgMsg(T("กำลังประมวลผลรูป…"));
  const url = URL.createObjectURL(f), im = new Image();
  im.onload = () => { LG.img = im; LG.name = f.name; $("#lgLbl").textContent = f.name + "  (" + im.naturalWidth + "×" + im.naturalHeight + T(")  — แตะเพื่อเลือกใหม่"); lgRender(); lgMsg(T("ตัวอย่างด้านบนคือภาพที่จะแสดงบนจอเกจ กด \"อัปโหลดไปเกจ\" เพื่อบันทึก")); };
  im.onerror = () => { lgMsg(T("เปิดรูปนี้ไม่ได้ (ลองรูป JPG / PNG)")); URL.revokeObjectURL(url); };
  im.src = url;
}

async function lgRefresh() {
  const top = $("#lgTop");
  try {
    const st = await fpJson("/logo/status"); LG.st = st; LG.W = st.w || 320; LG.H = st.h || 240;
    top.textContent = T("เชื่อมต่อเกจแล้ว · พื้นที่ว่างในเกจ ") + Math.round((st.free || 0) / 1024) + " KB";
    $("#lgCurTxt").textContent = st.custom ? T("ตอนนี้ใช้รูปที่คุณอัปโหลด") : T("ตอนนี้ใช้โลโก้เดิมของเฟิร์มแวร์");
    $("#lgReset").disabled = !st.custom;
    $("#lgShow").disabled = false;
    try {
      const r = await fetch(fpBase() + "/logo/raw", { cache: "no-store" });
      if (!r.ok) throw 0;
      const u8 = new Uint8Array(await r.arrayBuffer());
      if (u8.length === LG.W * LG.H * 2) { $("#lgCur").classList.remove("hide"); lgDraw565($("#lgCur"), u8, LG.W, LG.H); } else $("#lgCur").classList.add("hide");
    } catch (e) { $("#lgCur").classList.add("hide"); }
  } catch (e) {
    top.textContent = T("เชื่อมต่อเกจไม่ได้ — ต่อ Wi-Fi ของเกจก่อน");
    $("#lgShow").disabled = true; $("#lgReset").disabled = true;
  }
}
function lgOpen(on) { if (on) { LG.busy = false; lgUpd(); lgRefresh(); } }

function lgUpload() {
  if (!LG.bytes || LG.busy) return;
  LG.busy = true; lgUpd();
  const fd = new FormData(); fd.append("file", new Blob([LG.bytes], { type: "application/octet-stream" }), "logo.bin");
  const x = new XMLHttpRequest(); x.open("POST", fpBase() + "/logo/upload"); x.timeout = 30000;
  const bar = $("#lgBar"), fill = $("#lgFill"); bar.classList.remove("hide"); fill.style.width = "0";
  x.upload.onprogress = e => { if (e.lengthComputable) fill.style.width = (e.loaded * 100 / e.total) + "%"; };
  const done = () => { LG.busy = false; lgUpd(); setTimeout(() => bar.classList.add("hide"), 800); };
  x.onload = async () => {
    let r = {}; try { r = JSON.parse(x.responseText); } catch (e) {}
    done();
    if (r.ok) { lgMsg(T("บันทึกโลโก้ลงเกจแล้ว — จะแสดงตอนเปิดเครื่องครั้งถัดไป (กด \"ดูบนจอเกจ\" เพื่อดูเลย)")); toast(T("เปลี่ยนโลโก้สำเร็จ")); await lgRefresh(); }
    else lgMsg(T("อัปโหลดไม่สำเร็จ: ") + (FW(r.err) || x.status));
  };
  x.onerror = x.ontimeout = () => { done(); lgMsg(T("เชื่อมต่อเกจไม่ได้ / การเชื่อมต่อขาดระหว่างอัปโหลด")); };
  lgMsg(T("กำลังอัปโหลด…")); x.send(fd);
}

function initLogoPane() {
  $("#lgFile").onchange = e => { lgPick(e.target.files[0]); e.target.value = ""; };
  $$("#lgFit button").forEach(b => b.onclick = () => { LG.fit = b.dataset.v; $$("#lgFit button").forEach(o => o.classList.toggle("on", o === b)); lgRender(); });
  $("#lgDith").onclick = () => { LG.dither = !LG.dither; $("#lgDith").classList.toggle("on", LG.dither); lgRender(); };
  $("#lgSend").onclick = lgUpload;
  $("#lgShow").onclick = async () => {
    try { const r = await fpJson("/logo/show", { method: "POST" }); toast(r.ok ? T("สั่งเกจแสดงหน้าบูตแล้ว") : T("เกจไม่ว่าง: ") + (FW(r.err) || "")); } catch (e) { toast(T("เชื่อมต่อเกจไม่ได้")); }
  };
  $("#lgReset").onclick = async () => {
    if (!(await confirmBox(T("ลบรูปที่อัปโหลดและกลับไปใช้โลโก้เดิมของเฟิร์มแวร์?"), T("กลับเป็นโลโก้เดิม")))) return;
    try { const r = await fpJson("/logo/reset", { method: "POST" }); toast(r.ok ? T("กลับเป็นโลโก้เดิมแล้ว") : T("ลบไม่สำเร็จ: ") + (FW(r.err) || "")); } catch (e) { toast(T("เชื่อมต่อเกจไม่ได้")); }
    lgRefresh();
  };
}

/* ============================================================
   สีหน้าจอเกจ : ตั้งธีม / กำหนดสีเองได้จากมือถือเท่านั้น (เกจไม่มีเมนูปรับสี)
   5 กลุ่มหน้า x จานสี 12 บทบาท  ;  คำสั่งไปเกจ:
     T <กลุ่ม> <โหมด 0|1|2> <ธีม>   เลือก ดั้งเดิม / ธีมสำเร็จรูป / กำหนดเอง
     K <กลุ่ม> <บทบาท> <RGB565>     ตั้งสีทีละบทบาท (เกจเปลี่ยนเป็นกำหนดเองอัตโนมัติ)
     W                               บันทึกลง flash          G <หน้า>   สั่งเกจเด้งไปหน้านั้น
   ============================================================ */
const TH_ROLES = [["bg", T("พื้นหลัง")], ["panel", T("การ์ด / แถบ")], ["edge", T("เส้นขอบรอง")], ["grid", T("เส้นตาราง")], ["txt", T("ตัวหนังสือหลัก")], ["dim", T("ตัวหนังสือรอง")],
  ["frame", T("กรอบ / สีเน้น")], ["label", T("หัวข้อ / ฟ้า")], ["good", T("สีปกติ (เขียว)")], ["warn", T("สีเตือน (เหลือง)")], ["bad", T("สีอันตราย (แดง)")], ["mag", T("ม่วง / ชมพู")]];
const TH_GROUPS = [
  { n: T("เกจหลัก"), p: "HOME", pg: 0, img: true },
  { n: T("เกจ R"), p: "R1, R2, R3, R4", pg: 17,)NATHTML"
R"NATHTML( img: true },
  { n: T("เกจ R5–R12"), p: "R5, R6, R7, R8, R9, R10, R11, R12", pg: 10, img: true },
  { n: T("ข้อมูล"), p: "GRID, DATA, DTC, SYS", pg: 1, img: false },
  { n: T("ตั้งค่า"), p: "ALERT, VEHICLE, DISPLAY, PHONE, QR", pg: 5, img: false }];
const H = a => a.map(h => parseInt(h.slice(1), 16));                       // "#rrggbb" -> เลข
const TH_ORIG = H(["#000000", "#141924", "#465268", "#222834", "#f5f8ff", "#a5b0c4", "#00a3fc", "#02f0fd", "#2af933", "#fdee03", "#fc0a20", "#fa0efc"]);
const TH_PRESETS = [
  [T("แดงแข่ง"), H(["#050000", "#1a0606", "#6a2a2a", "#2a1414", "#fff2f2", "#c9a0a0", "#ff2d2d", "#ff9a3c", "#3dff6b", "#ffd400", "#ff2d2d", "#ff5ab0"])],
  [T("เขียวมาโทริกซ์"), H(["#000a02", "#041a0a", "#1f6b34", "#0f2b18", "#d8ffe0", "#6fb585", "#2bd64a", "#b6ff4a", "#39ff14", "#e5ff00", "#ff3b30", "#4affd0"])],
  [T("ส้มอำพัน"), H(["#0a0500", "#1d1204", "#7a5410", "#2e1f08", "#fff3d6", "#c9a25a", "#ff9a00", "#ffd24a", "#7dff4a", "#ffe14a", "#ff3b30", "#ff6aa8"])],
  [T("ม่วงนีออน"), H(["#06020c", "#150c26", "#5b3b92", "#251a3d", "#f6eeff", "#b9a3da", "#a54dff", "#ff7be6", "#3dffa0", "#ffe14a", "#ff3b6b", "#ff7be6"])],
  [T("ขาวคาร์บอน"), H(["#0b0b0c", "#18191b", "#5a5e66", "#282a2d", "#ffffff", "#aaafb8", "#c9ced6", "#ffffff", "#46f07a", "#ffd24a", "#ff4d4d", "#b8a2ff"])],
  [T("ฟ้าน้ำแข็ง"), H(["#03080f", "#0c1a2b", "#35608f", "#152a42", "#eef6ff", "#9ab8d8", "#4cc9ff", "#8ce6ff", "#46f0b0", "#ffd24a", "#ff4d5e", "#b48cff"])]];
const TH = { g: null, sel: null, wT: 0 };                  // g[i] = {m, p, c:[12 สีเป็นเลข RGB888]}
const hex6 = n => "#" + (n & 0xffffff).toString(16).padStart(6, "0");
const to565 = n => { const r = n >> 16 & 255, g = n >> 8 & 255, b = n & 255; return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3); };
const from565 = v => { const r = (v >> 11 & 31) * 255 / 31 | 0, g = (v >> 5 & 63) * 255 / 63 | 0, b = (v & 31) * 255 / 31 | 0; return (r << 16) | (g << 8) | b; };
function thLoad(o) {                                       // รับ {"t":"th","g":[{m,p,c:[RGB565 x12]} x5]} จากเกจ
  TH.g = o.g.map(x => ({ m: x.m, p: x.p, c: x.c.map(from565) }));
  if (typeof S !== "undefined" && S.page === "settings" && typeof setSub !== "undefined" && setSub === "theme" && !(document.activeElement && document.activeElement.type === "color")) thRender();
}
function thSaveSoon() { clearTimeout(TH.wT); TH.wT = setTimeout(() => send("W"), 900); }
function thSetMode(g, m, p) {
  const x = TH.g[g]; send("T " + g + " " + m + " " + p);
  x.m = m; if (m === 1) { x.p = p; x.c = TH_PRESETS[p][1].slice(); } else if (m === 0) x.c = TH_ORIG.slice();
  thSaveSoon();
}
function thSetRole(g, r, rgb) { const x = TH.g[g]; send("K " + g + " " + r + " " + to565(rgb)); x.m = 2; x.c[r] = rgb; thSaveSoon(); }
function thPreview(c) {
  const k = i => hex6(c[i]);
  const tile = (l, v, vc, fr) => '<div class="thTile" style="background:' + k(1) + ';border-color:' + fr + '"><i style="color:' + k(7) + '">' + l + '</i><b style="color:' + vc + '">' + v + "</b></div>";
  return '<div class="thMini" style="background:' + k(0) + ';border-color:' + k(6) + '"><div class="thBar" style="background:' + k(1) + ';border-color:' + k(2) + ';color:' + k(8) + '">● ONLINE<span style="color:' + k(5) + '">12.6V</span></div><div class="thGrid">' +
    tile("RPM", "6400", k(4), k(6)) + tile("ECT", "91", k(10), k(10)) + tile("AFR", "14.7", k(8), k(6)) + tile("BATT", "12.6", k(9), k(6)) + "</div></div>";
}
function thRender() {
  const pane = $("#thPane"); if (!pane) return;
  if (!TH.g) { pane.innerHTML = '<div class="note">' + (S.link === "on" ? T("กำลังอ่านค่าธีมจากเกจ…") : T("ยังไม่ได้เชื่อมต่อเกจ — ต่อ Wi-Fi NAT-GAUGE ก่อน")) + "</div>"; return; }
  let h = "";
  if (TH.sel == null) {
    h += T('<div class="opt"><div class="t">ใช้ธีมเดียวกันทุกกลุ่ม<small>แตะแล้วทุกหน้าเปลี่ยนพร้อมกัน</small></div></div><div class="thChips">') +
      T('<button data-thall="0:0">ดั้งเดิม</button>') + TH_PRESETS.map((p, i) => '<button data-thall="1:' + i + '">' + p[0] + "</button>").join("") + "</div>";
    h += T('<div class="opt"><div class="t">หรือตั้งแยกตามกลุ่มหน้า<small>แตะกลุ่มเพื่อเลือกธีม / กำหนดสีเอง</small></div></div>');
    h += TH_GROUPS.map((g, i) => {
      const x = TH.g[i], nm = x.m === 0 ? T("ดั้งเดิม") : x.m === 1 ? TH_PRESETS[x.p][0] : T("กำหนดเอง");
      return '<button class="srowbtn thRow" data-thg="' + i + '"><span class="t">' + g.n + "<small>" + g.p + " · " + nm + '</small></span><span class="thSw">' +
        [6, 7, 8, 10].map(j => '<i style="background:' + hex6(x.c[j]) + '"></i>').join("") + '</span><span class="ch" data-ic="chev"></span></button>';
    }).join("");
  } else {
    const i = TH.sel, g = TH_GROUPS[i], x = TH.g[i];
    h += T('<button class="btn ghost sm thBack" data-thback="1">‹ กลับรายการกลุ่ม</button><div class="opt"><div class="t">') + g.n + "<small>" + g.p + "</small></div></div>" + thPreview(x.c);
    h += '<div class="thChips"><button data-thm="0:0" class="' + (x.m === 0 ? "on" : "") + T('">ดั้งเดิม</button>') +
      TH_PRESETS.map((p, j) => '<button data-thm="1:' + j + '" class="' + (x.m === 1 && x.p === j ? "on" : "") + '">' + p[0] + "</button>").join("") + "</div>";
    if (g.img) h += T('<div class="note">กลุ่มนี้ใช้ภาพพื้นหลังสำเร็จรูป สีพื้นหลังและกรอบที่อยู่ในภาพจะไม่เปลี่ยน (เปลี่ยนเฉพาะตัวเลข ข้อความ และแถบที่เกจวาดทับ)</div>');
    h += T('<div class="opt"><div class="t">กำหนดสีเอง') + (x.m === 2 ? T("<small>ตอนนี้ใช้ค่ากำหนดเอง</small>") : T("<small>แตะช่องสีเพื่อแก้ (เริ่มจากธีมที่เลือกอยู่)</small>")) + "</div></div>";
    h += '<div class="thPick">' + TH_ROLES.map((r, j) => '<label><span>' + r[1] + '</span><input type="color" data-thc="' + j + '" value="' + hex6(x.c[j]) + '"></label>').join("") + "</div>";
    h += T('<div class="thBtns"><button class="btn sm" data-thpeek="1">ดูบนเกจ</button><button class="btn sm ghost" data-thmsg="1">บันทึกแล้วอัตโนมัติ</button></div>');
  }
  if (pane._h !== h) { pane.innerHTML = h; pane._h = h; if (typeof injectIcons === "function") injectIcons(pane); }
}
function thOpen() { if (!TH.g) { send("Q t"); } TH.sel = null; $("#thPane")._h = null; thRender(); }
function initTheme() {
  const pane = $("#thPane"); if (!pane) return;
  pane.addEventListener("click", e => {
    const t = e.target.closest("[data-thall],[data-thg],[data-thback],[data-thm],[data-thpeek],[data-thmsg]"); if (!t || !TH.g) return;
    if (t.dataset.thall) { const [m, p] = t.dataset.thall.split(":").map(Number); TH_GROUPS.forEach((_, g) => thSetMode(g, m, p)); toast(T("เปลี่ยนทุกกลุ่มแล้ว")); }
    else if (t.dataset.thg != null) TH.sel = +t.dataset.thg;
    else if (t.dataset.thback) TH.sel = null;
    else if (t.dataset.thm) { const [m, p] = t.dataset.thm.split(":").map(Number); thSetMode(TH.sel, m, p); }
    else if (t.dataset.thpeek) { send("G " + TH_GROUPS[TH.sel].pg); toast(T("สั่งเกจเด้งไปหน้า ") + TH_GROUPS[TH.sel].p.split(",")[0]); }
    else if (t.dataset.thmsg) toast(T("สีถูกบันทึกลงเกจอัตโนมัติหลังแก้"));
    pane._h = null; thRender();
  });
  pane.addEventListener("input", e => {                    // ลากเลือกสี : เปลี่ยนพรีวิวทันที ส่งไปเกจแบบหน่วงเล็กน้อย
    const j = e.target.dataset.thc; if (j == null || TH.sel == null) return;
    clearTimeout(TH.cT); const v = parseInt(e.target.value.slice(1), 16), g = TH.sel;
    TH.g[g].c[+j] = v; TH.g[g].m = 2;
    const mini = pane.querySelector(".thMini"); if (mini) mini.outerHTML = thPreview(TH.g[g].c);
    TH.cT = setTimeout(() => { thSetRole(g, +j, v); pane._h = null; }, 250);
  });
}
initTheme();

/* ============================================================
   เปลี่ยนชื่อ / รหัสผ่าน Wi-Fi ของเกจ (ตั้งค่า > เปลี่ยนชื่อ / รหัส Wi-Fi ของเกจ)
   คุยกับเกจที่ http://<ip>/wifi/*  (info / set / reset) ; เกจเก็บลง flash แล้วรีสตาร์ท Wi-Fi ของตัวเอง
   หมายเหตุ: ไฟล์นี้ถูกรวมหลัง 03-pages.js ที่เรียก initWifiPane() ตอนโหลด -> ห้ามมีตัวแปร const/let ระดับบนสุดในไฟล์นี้
   ============================================================ */
function wlMsg(t, cls) { const m = $()NATHTML"
R"NATHTML("#wlMsg"); m.textContent = t; m.className = "fpmsg" + (cls ? " " + cls : ""); }
function wlBytes(s) { try { return new TextEncoder().encode(s).length; } catch (e) { return unescape(encodeURIComponent(s)).length; } }
function wlCheck() {
  const ss = $("#wlSsid").value.trim(), p1 = $("#wlPass").value, p2 = $("#wlPass2").value, old = $("#wlOld").value;
  const ok = ss.length > 0 && wlBytes(ss) <= 32 && /^[\x20-\x7e]{8,63}$/.test(p1) && p1 === p2 && old.length > 0;
  $("#wlSave").disabled = !ok; $("#wlReset").disabled = !old.length;
  return ok;
}
function wlErr(code) {
  const m = { "WRONG PASSWORD": T("รหัสผ่านปัจจุบันไม่ถูกต้อง"), "BAD SSID (1-32 BYTES)": T("ชื่อ Wi-Fi ไม่ถูกต้อง (ต้องยาว 1–32 ไบต์)"), "BAD PASSWORD (8-63 CHARS)": T("รหัสผ่านใหม่ไม่ถูกต้อง (ต้อง 8–63 ตัว ใช้ตัวอังกฤษ/เลข/สัญลักษณ์)"), "BUSY": T("เกจกำลังรีสตาร์ท Wi-Fi อยู่ ลองใหม่อีกครั้ง") };
  return m[code] || FW(code) !== code && FW(code) || (code && code.indexOf("BUSY") === 0 ? T("เกจกำลังแฟลช ECU อยู่ ลองใหม่ภายหลัง") : code || T("ไม่สำเร็จ"));
}
async function wlPost(path, body) {
  const ac = new AbortController(), t = setTimeout(() => ac.abort(), 6000);
  try {
    const r = await fetch(fpBase() + path, { method: "POST", headers: { "Content-Type": "application/x-www-form-urlencoded" }, body: body, signal: ac.signal });
    return await r.json();
  } finally { clearTimeout(t); }
}
function wlDone(newName) {
  if (newName) { cfg.wifiName = newName; saveCfg(); }
  ["#wlPass", "#wlPass2", "#wlOld"].forEach(i => $(i).value = "");
  $("#wlSave").disabled = $("#wlReset").disabled = true;
  wlMsg(T("บันทึกแล้ว — เกจกำลังรีสตาร์ท Wi-Fi ในอีก 2–3 วินาที มือถือจะหลุดจากเกจ\nให้ไปที่ตั้งค่า Wi-Fi ของมือถือ แล้วต่อ ") + (newName ? T("ชื่อ \"") + newName + T("\" ด้วยรหัสผ่านใหม่") : T("ชื่อและรหัสผ่านเดิมจากโรงงาน (ตาม config.h)")) + T(" (เลือก \"คงการเชื่อมต่อไว้\") จากนั้นเปิดแอปอีกครั้ง"), "okk");
  $("#wlMsg").style.whiteSpace = "pre-line";
}
async function wlOpen(on) {
  if (!on) return;
  $("#wlMsg").style.whiteSpace = ""; wlMsg(T('เมื่อกด "บันทึก" เกจจะรีสตาร์ท Wi-Fi และมือถือจะหลุด ให้ไปต่อ Wi-Fi ชื่อใหม่ในตั้งค่าของมือถือ แล้วเปิดแอปอีกครั้ง'));
  $("#wlSsid").value = (S.st && S.st.ssid) || cfg.wifiName || "";
  wlCheck();
  try { const r = await fpJson("/wifi/info"); $("#wlTop").textContent = T("Wi-Fi ปัจจุบันของเกจ: ") + r.ssid; if (!$("#wlSsid").value) $("#wlSsid").value = r.ssid; }
  catch (e) { $("#wlTop").textContent = T("เชื่อมต่อเกจไม่ได้ — ต่อ Wi-Fi ของเกจก่อน (ถ้าเฟิร์มแวร์เกจเป็นรุ่นเก่า ต้องอัปโหลดเฟิร์มแวร์ใหม่ก่อน)"); }
}
function initWifiPane() {
  ["#wlSsid", "#wlPass", "#wlPass2", "#wlOld"].forEach(i => $(i).addEventListener("input", wlCheck));
  $("#wlShow").onclick = () => {
    const on = !$("#wlShow").classList.contains("on"); $("#wlShow").classList.toggle("on", on);
    ["#wlPass", "#wlPass2", "#wlOld"].forEach(i => $(i).type = on ? "text" : "password");
  };
  $("#wlSave").onclick = async () => {
    if (!wlCheck()) return;
    const ss = $("#wlSsid").value.trim(), p1 = $("#wlPass").value, old = $("#wlOld").value;
    if (!(await confirmBox(T("เปลี่ยนชื่อ Wi-Fi เป็น \"") + ss + T("\" และตั้งรหัสผ่านใหม่? มือถือจะหลุดจากเกจทันที ต้องต่อชื่อใหม่เอง"), T("บันทึก")))) return;
    $("#wlSave").disabled = true; wlMsg(T("กำลังส่งไปเกจ…"));
    try {
      const r = await wlPost("/wifi/set", "ssid=" + encodeURIComponent(ss) + "&pass=" + encodeURIComponent(p1) + "&old=" + encodeURIComponent(old));
      if (r.ok) wlDone(ss); else { wlMsg(T("ไม่สำเร็จ: ") + wlErr(r.err), "err"); wlCheck(); }
    } catch (e) { wlMsg(T("เชื่อมต่อเกจไม่ได้ — ตรวจว่าต่อ Wi-Fi ของเกจอยู่"), "err"); wlCheck(); }
  };
  $("#wlReset").onclick = async () => {
    const old = $("#wlOld").value; if (!old) return;
    if (!(await confirmBox(T("กลับไปใช้ชื่อและรหัสผ่าน Wi-Fi เดิมจากโรงงาน (ค่าใน config.h ของเฟิร์มแวร์)? มือถือจะหลุดจากเกจ"), T("กลับเป็นค่าเดิม")))) return;
    wlMsg(T("กำลังส่งไปเกจ…"));
    try {
      const r = await wlPost("/wifi/reset", "old=" + encodeURIComponent(old));
      if (r.ok) { cfg.wifiName = ""; saveCfg(); wlDone(""); } else { wlMsg(T("ไม่สำเร็จ: ") + wlErr(r.err), "err"); wlCheck(); }
    } catch (e) { wlMsg(T("เชื่อมต่อเกจไม่ได้ — ตรวจว่าต่อ Wi-Fi ของเกจอยู่"), "err"); wlCheck(); }
  };
}

/* หน้าโลโก้ตอนเปิดแอป (เฉพาะแอป APK/iOS ; หน้าเว็บบนเกจไม่แสดง) */
(() => {
  if (!(window.Capacitor && window.Capacitor.isNativePlatform())) return;
  const d = document.createElement("div"), img = new Image();
  d.style.cssText = "position:fixed;inset:0;z-index:99999;background:#000;transition:opacity .3s";
  img.style.cssText = "width:100%;height:100%;object-fit:contain";
  img.src = "splash.jpg"; d.appendChild(img); document.body.appendChild(d);
  setTimeout(() => { d.style.opacity = 0; setTimeout(() => d.remove(), 300); }, 2500);   // 2.5 วิ เท่าเกจ
})();

</script>
</body>
</html>
)NATHTML";
