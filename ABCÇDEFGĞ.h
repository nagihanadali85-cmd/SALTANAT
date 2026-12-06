<!DOCTYPE html>
<html lang="tr">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no,viewport-fit=cover">
<meta name="theme-color" content="#1b0e12">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<title>Saltanat: İmparatorluklar Savaşı</title>
<link rel="preconnect" href="https://fonts.googleapis.com">
<link href="https://fonts.googleapis.com/css2?family=Cinzel:wght@700;900&family=Inter:wght@400;600;800&display=swap" rel="stylesheet">
<style>
/* VOICE: destansı ama oyuncaklı, çocuklar ve arkadaşlar için
   IDEA: minyatür sanatındaki savaş meydanı + Osmanlı fermanı çerçevesi
   PICTURE: açık savaş haritası, nehir, komuta edilen nokta bölükleri
   COLOUR and TYPE: gece bordosu, altın, parşömen; Cinzel başlık, Inter metin
   LAYOUT: tam ekran oyun, üstte ordu güçleri, altta komut butonları */
:root{--bg:#1b0e12;--panel:#2a161b;--gold:#e2b64f;--parch:#f3e6c8;--ink:#f3e6c8;--red:#c8102e;--me:#3b8bff;--foe:#e5484d}
*{box-sizing:border-box;min-width:0;-webkit-tap-highlight-color:transparent}
html,body{margin:0;height:100%;overscroll-behavior:none;background:var(--bg);color:var(--ink);font:16px/1.45 Inter,system-ui,sans-serif;overflow:hidden;user-select:none;-webkit-user-select:none}
button{font:inherit;color:inherit;cursor:pointer;border:0;touch-action:manipulation}
button:focus-visible,input:focus-visible{outline:3px solid var(--gold);outline-offset:2px}
h1,h2,h3{font-family:Cinzel,Georgia,serif;margin:0;line-height:1.05;text-wrap:balance}
@media (prefers-reduced-motion:reduce){*,*::before,*::after{animation:none!important;transition:none!important}}
</style>
</head>
<body>
<style>
.scr{position:fixed;inset:0;display:none;flex-direction:column;align-items:center;justify-content:center;padding:24px 16px;overflow:auto;background:radial-gradient(ellipse at 50% 30%,#4a1d24 0%,#1b0e12 70%)}
.scr.on{display:flex}
.frame{width:min(760px,100%);border:2px solid var(--gold);border-radius:14px;padding:clamp(20px,4vw,36px);background:linear-gradient(#2a161bee,#1f1015ee);box-shadow:0 0 0 6px #1b0e12,0 0 0 8px #e2b64f55,0 20px 60px #000a;text-align:center}
.logo{font-size:clamp(44px,9vw,76px);color:var(--gold);letter-spacing:.04em;text-shadow:0 3px 0 #6b1d14,0 8px 30px #000}
.sub{font-family:Cinzel,serif;font-size:clamp(16px,3vw,22px);margin:.3em 0 1.2em;color:var(--parch)}
.btns{display:grid;gap:12px;max-width:420px;margin:0 auto}
.b{min-height:52px;padding:12px 18px;border-radius:10px;background:linear-gradient(#e9c464,#b8892a);color:#2a1205;font-weight:800;font-size:17px;box-shadow:0 4px 0 #6d4a12}
.b:active{transform:translateY(2px);box-shadow:0 2px 0 #6d4a12}
.b.alt{background:linear-gradient(#5a2a32,#3c1a20);color:var(--parch);box-shadow:0 4px 0 #1a0a0d;border:1px solid #e2b64f66}
.b:disabled{opacity:.45;cursor:default}
.row{display:flex;gap:10px;flex-wrap:wrap;justify-content:center}
.row .b{flex:1 1 120px}
.inp{min-height:52px;width:100%;border-radius:10px;border:2px solid var(--gold);background:#120709;color:var(--parch);font:800 24px Inter;text-align:center;letter-spacing:.3em;text-transform:uppercase}
.note{font-size:14px;opacity:.75;margin-top:14px}
.err{color:#ff8a8a;min-height:1.4em;margin-top:8px;font-weight:600}
.code{font:900 clamp(40px,10vw,64px) Cinzel,serif;color:var(--gold);letter-spacing:.15em;margin:.2em 0}
.spin{width:36px;height:36px;border:4px solid #e2b64f44;border-top-color:var(--gold);border-radius:50%;margin:14px auto;animation:sp 1s linear infinite}
@keyframes sp{to{transform:rotate(360deg)}}
</style>

<section id="menu" class="scr on">
  <div class="frame">
    <h1 class="logo">SALTANAT</h1>
    <p class="sub">İmparatorluklar Savaşı · 1453 – 1774</p>
    <div class="btns">
      <button class="b" id="bAi">Bilgisayara karşı</button>
      <div class="row" id="diffRow" style="display:none">
        <button class="b alt" data-d="0">Kolay</button><button class="b alt" data-d="1">Normal</button><button class="b alt" data-d="2">Zor</button>
      </div>
      <button class="b" id="bHost">Online oda kur</button>
      <button class="b alt" id="bJoin">Arkadaşının odasına katıl</button>
      <button class="b alt" id="bFs">Tam ekran oyna</button>
      <div id="joinBox" style="display:none;gap:10px" class="btns">
        <input id="codeIn" class="inp" maxlength="5" placeholder="KOD" autocomplete="off">
        <button class="b" id="bJoinGo">Devam</button>
      </div>
    </div>
    <p class="note">Ordunu kur, birliklerini dilediğin gibi diz ve savaşta komuta et: yürüt, saldırt, dizilişini değiştir. Düşman ordusunu bozguna uğratan kazanır. İki kişilik online oyun için biri oda kurar, diğeri kodla katılır.</p>
  </div>
</section>

<style>
.grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(210px,1fr));gap:12px;margin:16px 0;text-align:left}
.emp{position:relative;padding:14px;border-radius:12px;background:#1a0b0e;border:2px solid #e2b64f33;transition:transform .15s,border-color .15s}
.emp:hover{transform:translateY(-2px)}
.emp.sel{border-color:var(--gold);box-shadow:0 0 0 3px #e2b64f44}
.emp h3{font-size:18px;color:var(--parch);display:flex;gap:10px;align-items:center}
.emp .y{font-size:13px;opacity:.7;margin:2px 0 8px}
.emp p{margin:4px 0;font-size:13.5px}
.emp b{color:var(--gold)}
.flag{width:34px;height:24px;flex:none;border-radius:3px;box-shadow:0 0 0 1px #0006}
.fact{background:#120709;border-left:4px solid var(--gold);padding:12px 14px;border-radius:6px;text-align:left;font-size:15px;margin:10px 0 16px}
.wide{width:min(1000px,100%)}
</style>

<section id="pick" class="scr">
  <div class="frame wide">
    <h2 style="font-size:clamp(26px,5vw,40px);color:var(--gold)">İmparatorluğunu seç</h2>
    <div class="grid" id="empGrid"></div>
    <div class="fact" id="empFact"></div>
    <div class="row" style="max-width:520px;margin:0 auto">
      <button class="b alt" id="bBack">Geri</button>
      <button class="b" id="bGo" disabled>Savaşa başla</button>
    </div>
  </div>
</section>

<section id="lobby" class="scr">
  <div class="frame">
    <h2 style="font-size:28px;color:var(--gold)" id="lobT">Oda kuruluyor</h2>
    <div id="lobBody"><div class="spin"></div></div>
    <div class="err" id="lobErr"></div>
    <button class="b alt" id="bLobBack" style="margin-top:12px">Ana menü</button>
  </div>
</section>

<style>
.ucards{display:grid;grid-template-columns:repeat(auto-fit,minmax(190px,1fr));gap:12px;margin:16px 0;text-align:left}
.uc{padding:14px;border-radius:12px;background:#1a0b0e;border:2px solid #e2b64f33}
.uc h3{font-size:18px}
.uc .r{font-size:13px;opacity:.75;margin:2px 0 6px}
.uc .st{font-size:13px;margin:2px 0}
.cnt{display:flex;align-items:center;justify-content:space-between;gap:8px;margin-top:10px}
.cnt button{width:48px;height:44px;border-radius:8px;background:#3c1a20;border:1px solid #e2b64f66;font-size:22px;font-weight:800}
.cnt b{font:900 26px Cinzel,serif;color:var(--gold);min-width:2ch;text-align:center}
.bud{font:800 20px Inter;color:var(--gold)}
#game{position:fixed;inset:0;display:none;flex-direction:column;background:#120709;padding:env(safe-area-inset-top) env(safe-area-inset-right) env(safe-area-inset-bottom) env(safe-area-inset-left)}
#game.on{display:flex}
#hud{display:grid;grid-template-columns:1fr auto 1fr;gap:10px;align-items:center;padding:6px 10px;background:var(--panel);border-bottom:2px solid #e2b64f55}
.cas{display:flex;align-items:center;gap:8px;font-weight:700;font-size:14px}
.cas.r{flex-direction:row-reverse;text-align:right}
.hpb{flex:1;height:14px;background:#0008;border-radius:7px;overflow:hidden;box-shadow:inset 0 0 0 1px #fff2}
.hpb i{display:block;height:100%;width:100%;transition:width .2s}
#hpMe i{background:linear-gradient(#5aa2ff,#2a6be0)}#hpFoe i{background:linear-gradient(#ff7b7b,#c22a2a);margin-left:auto}
.nm{white-space:nowrap;overflow:hidden;text-overflow:ellipsis;max-width:30vw}
#mid{font:800 15px Inter;color:var(--gold);text-align:center;white-space:nowrap}
#wrap{flex:1;position:relative;display:flex;align-items:center;justify-content:center;overflow:hidden}
#cv{display:block;touch-action:none}
#zoom{position:absolute;top:8px;right:8px;display:flex;flex-direction:column;gap:6px}
#zoom button{min-width:44px;height:44px;border-radius:10px;background:#1a120cd9;border:1px solid #e2b64f77;font-weight:800;font-size:20px;padding:0 8px}
#zoom button.t{font-size:12px}#zoom button.off{opacity:.6}
#rot{position:absolute;inset:0;z-index:5;display:none;flex-direction:column;align-items:center;justify-content:center;gap:16px;background:#120709f2;text-align:center;padding:24px}
#rot .ph{width:70px;height:110px;border:4px solid var(--gold);border-radius:14px;animation:rt 2.2s ease-in-out infinite}
@keyframes rt{0%,30%{transform:rotate(0)}60%,100%{transform:rotate(90deg)}}
@media (orientation:portrait) and (max-width:760px){#game:not(.portraitOk) #rot{display:flex}}
@media (max-height:500px){#hint{font-size:11.5px;padding:4px 8px}#zoom button{min-width:38px;height:38px}#banner{top:4%}}
#banner{position:absolute;left:0;right:0;top:8%;display:flex;flex-direction:column;align-items:center;pointer-events:none;background:linear-gradient(90deg,#0000,#1a120cdd 15%,#1a120cdd 85%,#0000);padding:10px 12px;font:900 clamp(22px,4.6vw,46px) Cinzel,serif;color:#fff;text-shadow:0 2px 6px #000;opacity:0;transition:opacity .5s;text-align:center}
#banner small{font:700 clamp(14px,2.4vw,22px) Cinzel,serif;color:var(--parch);opacity:.9}
#banner.on{opacity:1}
#hint{transition:opacity .6s;position:absolute;bottom:8px;left:50%;transform:translateX(-50%);background:#1a120ccc;padding:6px 12px;border-radius:8px;font-size:13px;pointer-events:none;max-width:94%;text-align:center}
.ctl{display:none;gap:6px;padding:8px;background:var(--panel);border-top:2px solid #e2b64f55;overflow-x:auto;align-items:stretch}
.ctl.on{display:flex}
.grp{flex:none;display:flex;gap:6px;padding-right:6px;border-right:1px solid #e2b64f33}
.grp:last-child{border:0}
.cb{flex:none;position:relative;min-width:72px;min-height:58px;border-radius:10px;background:linear-gradient(#4b2229,#2e1318);border:1px solid #e2b64f55;padding:4px 8px;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:1px;overflow:hidden}
.cb .n{font-weight:800;font-size:13px;line-height:1.1;white-space:nowrap}
.cb .k{font-size:10.5px;opacity:.6;white-space:nowrap}
.cb.on{background:linear-gradient(#e9c464,#b8892a);color:#2a1205}
.cb.go{background:linear-gradient(#e9c464,#b8892a);color:#2a1205;min-width:120px}
.cb.sp{background:linear-gradient(#8a1a2a,#4a0d16);border-color:var(--gold);min-width:110px}
.cb.no{filter:grayscale(.8) brightness(.7)}
.cb .cd{position:absolute;left:0;right:0;bottom:0;background:#0009;height:0}
@media (max-height:500px){.cb{min-height:46px;min-width:60px}.cb .k{display:none}#hud{padding:3px 8px}}
</style>

<section id="army" class="scr">
  <div class="frame wide">
    <h2 style="font-size:clamp(26px,5vw,40px);color:var(--gold)">Ordunu kur</h2>
    <p style="margin:.4em 0 0">Hazine 1500 akçe: <span class="bud" id="budT"></span></p>
    <div class="ucards" id="ucards"></div>
    <h3 style="font-size:22px;color:var(--gold);margin-top:6px">Komutanını seç</h3>
    <div class="ucards" id="cmdCards"></div>
    <div class="row" style="max-width:520px;margin:0 auto">
      <button class="b alt" id="bArmyBack">Ana menü</button>
      <button class="b" id="bArmyGo">Birlikleri diz</button>
    </div>
  </div>
</section>

<section id="game">
  <div id="hud">
    <div class="cas"><span class="nm" id="nmMe">Sen</span><div class="hpb" id="hpMe"><i></i></div></div>
    <div id="mid">Diziliş</div>
    <div class="cas r"><span class="nm" id="nmFoe">Rakip</span><div class="hpb" id="hpFoe"><i></i></div></div>
  </div>
  <div id="wrap"><canvas id="cv"></canvas><div id="banner"></div><div id="hint"></div><div id="zoom"><button id="zIn" aria-label="Yakınlaştır">+</button><button id="zOut" aria-label="Uzaklaştır">−</button><button class="t" id="zAll">Tümü</button><button class="t" id="fsBtn">Tam<br>ekran</button><button class="t" id="sndBtn">Ses<br>açık</button></div><div id="rot"><div class="ph"></div><h3 style="font-size:24px;color:var(--gold)">Telefonu yan çevir</h3><p style="margin:0;max-width:300px">Savaş alanı yatay ekranda çok daha rahat görünür.</p><button class="b alt" id="rotOk">Böyle devam et</button></div></div>
  <div class="ctl" id="ctlD">
    <div class="grp"><button class="cb" data-df="0"><span class="n">Hat</span><span class="k">H · geniş cephe</span></button><button class="cb" data-df="1"><span class="n">Blok</span><span class="k">B · derin düzen</span></button></div>
    <div class="grp"><button class="cb lnb" data-ln="1"><span class="n">Çizerek diz</span><span class="k">sağ tık + sürükle</span></button></div>
    <div class="grp"><button class="cb" id="bDef"><span class="n">Varsayılan</span><span class="k">dizilişe dön</span></button></div>
    <div class="grp" style="margin-left:auto"><button class="cb go" id="bReady"><span class="n">Savaşa hazırım</span><span class="k">Enter</span></button></div>
  </div>
  <div class="ctl" id="ctlB">
    <div class="grp" id="groups"></div><div class="grp"><button class="cb lnb" data-ln="1"><span class="n">Çizerek diz</span><span class="k">sağ tık + sürükle</span></button><button class="cb" id="bMulti"><span class="n">Çoklu</span><span class="k">çok birlik seç</span></button></div>
    <div class="grp">
      <button class="cb" data-o="ch"><span class="n">Hücum</span><span class="k">F</span></button>
      <button class="cb" data-o="st"><span class="n">Dur</span><span class="k">G</span></button>
      <button class="cb" data-o="f0"><span class="n">Hat</span><span class="k">H</span></button>
      <button class="cb" data-o="f1"><span class="n">Blok</span><span class="k">B</span></button>
    </div>
    <div class="grp"><button class="cb sp" id="bSp"><span class="n" id="spN">Özel güç</span><span class="k" id="spR">Boşluk</span><i class="cd" id="spCd"></i></button></div>
  </div>
</section>

<section id="end" class="scr" style="background:#000b">
  <div class="frame">
    <h2 class="logo" id="endT" style="font-size:clamp(40px,8vw,64px)">Zafer!</h2>
    <p class="sub" id="endS"></p>
    <div class="fact" id="endF"></div>
    <div class="row" style="max-width:460px;margin:0 auto">
      <button class="b" id="bAgain">Tekrar oyna</button>
      <button class="b alt" id="bMenu">Ana menü</button>
    </div>
  </div>
</section>

<script>
{
const $=id=>document.getElementById(id);
const W=1600,H=900,ZONE=[[70,540],[1060,1530]],BR=[230,450,670],LY=BR;
const ROLE=[
 {n:'Piyade',N:24,mh:1200,dmg:60,rng:0,spd:34,atk:1,cost:100,d:'Sağlam, cepheyi tutar. Atlıya karşı güçlü.'},
 {n:'Menzilli',N:16,mh:640,dmg:42,rng:240,spd:32,atk:1.4,cost:130,d:'Uzaktan ateş eder. Piyadeye karşı güçlü.'},
 {n:'Süvari',N:10,mh:1100,dmg:85,rng:0,spd:78,atk:1,cost:180,d:'Çok hızlı, hücumda çok sert. Menzilliyi ezer.'},
 {n:'Top',N:3,mh:420,dmg:130,rng:400,spd:16,atk:4,cost:220,d:'Çok uzağa atar, toplu birliklere ağır hasar.'},
 {n:'Komutan',N:8,mh:1500,dmg:75,rng:0,spd:70,atk:1,cost:0}];
const MUL=[[1,1,1.6,1.2,1.3],[1.3,1,1,1.2,1],[1,1.6,1,1.4,1],[1,1,1,1,1],[1,1.4,1,1.3,1]];
const BUD=1500,MAXR=14;
const EMP=[
 {id:'osm',ad:'Osmanlı İmparatorluğu',yil:'1299–1922',c:'#c8102e',c2:'#f4efe4',u:['Azap','Yeniçeri','Sipahi','Şahi Topu'],sp:'Mehter Marşı',spd:'10 saniye boyunca tüm askerlerin %40 daha hızlı, %30 daha güçlü.',bonus:'Yeniçeri tüfekleri %20 daha güçlü.',cd:45,mod:{dmg:[1,1.2,1,1]},
  bil:'Yeniçeri Ocağı 14. yüzyılda kuruldu ve Avrupa’nın ilk düzenli, maaşlı piyade ordularından biri oldu. Fatih Sultan Mehmet 1453’te İstanbul’u dev toplarla fethetti; savaşlarda mehter takımı askerlere moral verirdi.'},
 {id:'saf',ad:'Safevi Devleti',yil:'1501–1736',c:'#1f7a4a',c2:'#f0d36b',u:['Gulam','Tüfengçi','Kızılbaş Atlı','Zamburak'],sp:'Kızılbaş Akını',spd:'Savaş alanına bedava bir Kızılbaş atlı birliği gelir.',bonus:'Atlılar %20 dayanıklı, %15 hızlı.',cd:50,mod:{hp:[1,1,1.2,1],spd:[1,1,1.15,1]},
  bil:'Safevi Devleti’ni 1501’de Şah İsmail kurdu. 1514’teki Çaldıran Savaşı’nda Yavuz Sultan Selim’in topları ve tüfekli yeniçerileri Safevi atlılarını yendi. Zamburak, deve sırtına yerleştirilmiş küçük bir toptu.'},
 {id:'mem',ad:'Memlük Sultanlığı',yil:'1250–1517',c:'#d9a400',c2:'#7a1f1f',u:['Halka Piyadesi','Memlük Okçusu','Memlük Atlısı','Mancınık'],sp:'Ok Yağmuru',spd:'Haritada seçtiğin yere ok yağdırır.',bonus:'Okçuların menzili daha uzun.',cd:40,mod:{rng:[0,45,0,0]},
  bil:'Memlükler Mısır ve Suriye’yi yaklaşık 250 yıl yönetti; 1260’ta Ayn Calut’ta Moğolları durdurdular. Yavuz Sultan Selim 1516 Mercidabık ve 1517 Ridaniye savaşlarıyla Memlük Sultanlığı’na son verdi.'},
 {id:'hab',ad:'Habsburg İmparatorluğu',yil:'16.–19. yüzyıl',c:'#2a2a2a',c2:'#f2c200',u:['Landsknecht','Arkebüzcü','Kürasiyer','Kuşatma Topu'],sp:'Savunma Hattı',spd:'Bütün birlikler toparlanır ve 8 saniye boyunca hasarın yarısını alır.',bonus:'Piyadeler %30 dayanıklı.',cd:50,mod:{hp:[1.3,1,1,1],dmg:[1,1,1,1.15]},
  bil:'Osmanlılar Habsburg başkenti Viyana’yı iki kez kuşattı: 1529’da Kanuni Sultan Süleyman, 1683’te Merzifonlu Kara Mustafa Paşa. İki kuşatmada da şehir alınamadı.'},
 {id:'leh',ad:'Lehistan',yil:'1569–1795',c:'#efe9da',c2:'#b3202a',u:['Mızrakçı','Hayduk Tüfekçi','Kanatlı Süvari','Leh Topu'],sp:'Husarz Hücumu',spd:'Savaş alanına çok güçlü bir kanatlı süvari birliği gelir.',bonus:'Süvariler %25 daha güçlü.',cd:55,mod:{dmg:[1,1,1.25,1]},
  bil:'Lehistan’ın kanatlı süvarileri (husarz) sırtlarındaki tüylü kanatlarla ünlüydü. 1683’te Kral Jan Sobieski komutasında Viyana kuşatmasının kırılmasında büyük rol oynadılar.'},
 {id:'rus',ad:'Rus Çarlığı',yil:'1547–1721',c:'#2e4f9e',c2:'#f0c75e',u:['Mızraklı Piyade','Strelets','Kazak Atlısı','Rus Topu'],sp:'Kış Generali',spd:'Düşman askerleri 10 saniye yavaşlar.',bonus:'Birlikler %12 daha ucuz.',cd:45,mod:{cost:.88,hp:[1.1,1,1,1]},
  bil:'Streletsler, 16. yüzyılda Korkunç İvan döneminde kurulan tüfekli Rus piyadeleriydi. 1711 Prut Seferi’nde Baltacı Mehmet Paşa, Deli Petro’nun ordusunu kuşatıp barışa zorladı.'}];
const bg=document.createElement('canvas');bg.width=W;bg.height=H;
const RIVER=y=>800+Math.sin(y/140)*38+Math.sin(y/53)*10;
{const b=bg.getContext('2d');let sd=11;const R=()=>(sd=(sd*9301+49297)%233280)/233280;
 const g=b.createLinearGradient(0,0,W,H);g.addColorStop(0,'#9c9a62');g.addColorStop(.5,'#aba771');g.addColorStop(1,'#928f58');b.fillStyle=g;b.fillRect(0,0,W,H);
 for(let i=0;i<260;i++){const x=R()*W,y=R()*H,r=30+R()*120,l=R()<.5;const rg=b.createRadialGradient(x,y,0,x,y,r);rg.addColorStop(0,l?'rgba(214,205,150,.18)':'rgba(92,98,52,.16)');rg.addColorStop(1,'rgba(0,0,0,0)');b.fillStyle=rg;b.fillRect(x-r,y-r,r*2,r*2)}
 for(let i=0;i<2600;i++){b.fillStyle=R()<.5?'rgba(70,74,38,.25)':'rgba(220,212,160,.22)';b.fillRect(R()*W,R()*H,1+R()*2,1+R()*2)}
 for(const y of LY){b.save();b.globalAlpha=.5;b.strokeStyle='#c9bb86';b.lineWidth=58;b.lineCap='round';b.beginPath();b.moveTo(30,y);for(let x=30;x<=1570;x+=50)b.lineTo(x,y+Math.sin(x/90+y)*4);b.stroke();
  b.globalAlpha=.35;b.strokeStyle='#d8cb98';b.lineWidth=34;b.stroke();b.restore();
  for(let i=0;i<160;i++){b.fillStyle=R()<.5?'rgba(120,105,62,.35)':'rgba(235,225,185,.35)';b.fillRect(40+R()*1520,y-24+R()*48,2,2)}}
 const path=(off)=>{b.beginPath();for(let y=-20;y<=H+20;y+=10)b.lineTo(RIVER(y)+off,y)};
 b.lineCap='round';b.lineJoin='round';
 path(0);b.strokeStyle='rgba(60,70,40,.45)';b.lineWidth=58;b.stroke();
 path(0);b.strokeStyle='#3d6f8e';b.lineWidth=44;b.stroke();
 path(0);b.strokeStyle='#5a8fb0';b.lineWidth=30;b.stroke();
 path(-6);b.strokeStyle='rgba(170,210,230,.45)';b.lineWidth=4;b.stroke();
 for(const y of LY){const x=RIVER(y);b.save();b.translate(x,y);b.fillStyle='rgba(0,0,0,.3)';b.fillRect(-40,-28,84,60);
  b.fillStyle='#7a5631';b.fillRect(-42,-30,84,60);for(let k=-40;k<40;k+=8){b.fillStyle=(k/8)%2?'#8f683d':'#a07648';b.fillRect(k,-28,7,56)}
  b.fillStyle='#4f3820';b.fillRect(-42,-32,84,5);b.fillRect(-42,27,84,5);b.restore()}
 const forest=(cx,cy,n,sp)=>{const pts=[];for(let i=0;i<n;i++)pts.push([cx+(R()-.5)*sp[0],cy+(R()-.5)*sp[1],14+R()*16]);
  for(const [x,y,r] of pts){b.fillStyle='rgba(30,40,20,.35)';b.beginPath();b.arc(x+6,y+8,r,0,7);b.fill()}
  for(const [x,y,r] of pts){b.fillStyle='#2c4520';b.beginPath();b.arc(x,y,r,0,7);b.fill()}
  for(const [x,y,r] of pts){b.fillStyle='#3d5e2a';b.beginPath();b.arc(x-r*.25,y-r*.25,r*.7,0,7);b.fill();b.fillStyle='rgba(120,150,70,.35)';b.beginPath();b.arc(x-r*.4,y-r*.4,r*.3,0,7);b.fill()}};
 for(const [x,y,n,w,h] of [[260,70,40,300,90],[560,60,26,240,70],[1050,65,30,260,80],[1340,75,40,280,100],[300,850,40,320,90],[620,860,22,220,60],[1000,855,28,260,70],[1330,840,40,300,100],[480,340,10,120,40],[1150,560,12,140,40],[1180,340,8,100,36],[420,560,9,110,36]])forest(x,y,n,[w,h]);
 for(let i=0;i<26;i++){const x=200+R()*1200,y=R()<.5?300+R()*60:520+R()*60;if(Math.abs(x-RIVER(y))<70)continue;b.fillStyle='rgba(80,90,45,.5)';b.beginPath();b.ellipse(x,y,10+R()*10,5+R()*4,0,0,7);b.fill()}
 const vg=b.createRadialGradient(W/2,H/2,H*.35,W/2,H/2,W*.62);vg.addColorStop(0,'rgba(0,0,0,0)');vg.addColorStop(1,'rgba(20,14,6,.55)');b.fillStyle=vg;b.fillRect(0,0,W,H);
 b.fillStyle='rgba(120,90,30,.08)';b.fillRect(0,0,W,H)}
const EMB=Array.from({length:40},(_,i)=>({x:Math.random()*W,y:Math.random()*H,s:.4+Math.random(),p:Math.random()*7}));
function embers(t,dt){for(const e of EMB){e.y-=dt*30*e.s;e.x+=Math.sin(t+e.p)*dt*12;if(e.y<-10){e.y=H+10;e.x=Math.random()*W}
 const a=.35+.35*Math.sin(t*3+e.p);ctx.fillStyle=`rgba(255,${150+Math.floor(60*e.s)},60,${a})`;ctx.fillRect(e.x,e.y,2.2,2.2)}}

function flag(c,id,x,y,w,h,t){c.save();c.translate(x,y);const wv=k=>Math.sin(t*4+k)*2;c.beginPath();c.moveTo(0,0);c.lineTo(w,wv(0));c.lineTo(w,h+wv(1));c.lineTo(0,h);c.closePath();c.clip();
 const band=(cols)=>cols.forEach((col,i)=>{c.fillStyle=col;c.fillRect(0,i*h/cols.length-3,w,h/cols.length+6)});
 if(id==='osm'){band(['#c8102e']);c.fillStyle='#fff';c.beginPath();c.arc(w*.42,h/2,h*.3,0,7);c.fill();c.fillStyle='#c8102e';c.beginPath();c.arc(w*.5,h/2,h*.25,0,7);c.fill();c.fillStyle='#fff';c.beginPath();c.arc(w*.68,h/2,h*.09,0,7);c.fill()}
 else if(id==='saf'){band(['#1f7a4a']);c.fillStyle='#f0d36b';c.beginPath();c.arc(w/2,h/2,h*.22,0,7);c.fill();for(let i=0;i<10;i++){const a=i*Math.PI/5;c.fillRect(w/2+Math.cos(a)*h*.32-2,h/2+Math.sin(a)*h*.32-2,4,4)}}
 else if(id==='mem')band(['#d9a400','#7a1f1f','#d9a400']);else if(id==='hab')band(['#2a2a2a','#f2c200']);else if(id==='leh')band(['#f4f1ea','#c8102e']);else band(['#fff','#2e4f9e','#c8102e']);c.restore()}

function shade(hex,k){const n=parseInt(hex.slice(1),16);let r=n>>16,g=n>>8&255,b=n&255;const f=v=>Math.max(0,Math.min(255,Math.round(k<0?v*(1+k):v+(255-v)*k)));return`rgb(${f(r)},${f(g)},${f(b)})`}

const CMD={
 osm:[{ad:'Fatih Sultan Mehmet',b:'top',bd:'Toplar %30 daha güçlü.',bil:'Fatih Sultan Mehmet 1453’te İstanbul’u kuşatırken dev toplar döktürdü ve gemileri karadan yürüterek Haliç’e indirdi.'},
  {ad:'Yavuz Sultan Selim',b:'tufek',bd:'Tüfekli birlikler %20 daha güçlü.',bil:'Yavuz Sultan Selim 1514’te Çaldıran’da Safevileri, 1516–1517’de Memlükleri yendi; topçu ve tüfekli yeniçeriler zaferlerin anahtarıydı.'},
  {ad:'Kanuni Sultan Süleyman',b:'hp',bd:'Bütün birlikler %10 daha dayanıklı.',bil:'Kanuni Sultan Süleyman 46 yıl hüküm sürdü; 1526’da Mohaç’ta Macar ordusunu yendi ve 1529’da Viyana’yı kuşattı.'}],
 saf:[{ad:'Şah İsmail',b:'atli',bd:'Atlılar %20 güçlü, %10 hızlı.',bil:'Şah İsmail Safevi Devleti’ni 1501’de, henüz 14 yaşındayken kurdu. Kızılbaş atlıları ordusunun belkemiğiydi.'},
  {ad:'Şah Abbas',b:'tufek',bd:'Tüfekli birlikler %20 daha güçlü.',bil:'Büyük Şah Abbas orduyu yeniledi; tüfekçi ve topçu birlikleri kurdu, başkenti İsfahan’a taşıdı.'}],
 mem:[{ad:'Sultan Baybars',b:'hucum',bd:'Atlı hücumları çok daha sert.',bil:'Baybars 1260’ta Ayn Calut’ta Moğolları yenen Memlük ordusunun komutanlarındandı; sonra sultan oldu.'},
  {ad:'Tomanbay',b:'moral',bd:'Komutan çevresi daha geniş, birlikler zor bozulur.',bil:'Tomanbay son Memlük sultanıydı. 1517’de Ridaniye’de Yavuz Sultan Selim’e yenildi ama sonuna kadar direndi.'}],
 hab:[{ad:'Lorraine Dükü Karl',b:'piyade',bd:'Piyadeler %20 daha dayanıklı.',bil:'Lorraine Dükü Karl, 1683 Viyana Kuşatması’nda şehri kurtarmaya gelen İmparatorluk ordusunun komutanıydı.'},
  {ad:'Savoyalı Prens Eugen',b:'moral',bd:'Komutan çevresi daha geniş, birlikler zor bozulur.',bil:'Savoyalı Prens Eugen 1697’de Zenta’da Osmanlı ordusunu yendi; bu yenilgi 1699 Karlofça Antlaşması’na giden yolu açtı.'}],
 leh:[{ad:'III. Jan Sobieski',b:'hucum',bd:'Atlı hücumları çok daha sert.',bil:'Lehistan Kralı III. Jan Sobieski, 1683’te Viyana önünde tarihin en büyük süvari hücumlarından birini yönetti.'},
  {ad:'Jan Karol Chodkiewicz',b:'piyade',bd:'Piyadeler %20 daha dayanıklı.',bil:'Chodkiewicz 1621 Hotin Savaşı’nda Leh ordusuna komuta etti; kuşatma sırasında hastalanıp öldü.'}],
 rus:[{ad:'Korkunç İvan',b:'top',bd:'Toplar %30 daha güçlü.',bil:'Korkunç İvan 1552’de Kazan’ı uzun bir kuşatmanın ardından aldı; Strelets birliklerini o kurdu.'},
  {ad:'Deli Petro',b:'hp',bd:'Bütün birlikler %10 daha dayanıklı.',bil:'Deli Petro Rus ordusunu Avrupa usulüne göre yeniledi. 1711 Prut Seferi’nde Osmanlı ordusu tarafından kuşatıldı.'}]};
const cmdOf=o=>CMD[EMP[S.p[o].e].id][S.p[o].cmd||0];
let cmdSel=0;
let mode=null,me=0,myEmp=-1,diff=1,S=null,peer=null,conn=null,gEmps=[0,0],sendAcc=0,running=false,phase='',joinCode='';
let cnt=[4,3,2,1],D=null,sel=new Set(),marks=new Map(),aim=false,myArmy=null,foeArmy=null,ai=null;

// ---------- ekranlar ----------
function show(id){for(const s of document.querySelectorAll('.scr,#game'))s.classList.toggle('on',s.id===id)}
function flagCss(e){const f={osm:'linear-gradient(#c8102e,#c8102e)',saf:'linear-gradient(#1f7a4a,#1f7a4a)',mem:'linear-gradient(#d9a400 0 40%,#7a1f1f 40% 60%,#d9a400 60%)',hab:'linear-gradient(#2a2a2a 50%,#f2c200 50%)',leh:'linear-gradient(#f4f1ea 50%,#c8102e 50%)',rus:'linear-gradient(#fff 33%,#2e4f9e 33% 66%,#c8102e 66%)'};return f[EMP[e].id]}
function renderPick(){
 $('empGrid').innerHTML=EMP.map((e,i)=>`<button class="emp${i===myEmp?' sel':''}" data-e="${i}"><h3><span class="flag" style="background:${flagCss(i)}"></span>${e.ad}</h3><div class="y">${e.yil}</div><p><b>${e.sp}:</b> ${e.spd}</p><p><b>Üstünlük:</b> ${e.bonus}</p><p style="opacity:.8">${e.u.join(' · ')}</p></button>`).join('');
 $('empFact').textContent=myEmp<0?'Bir imparatorluk seç; her birinin askerleri, özel gücü ve tarihi farklı.':'Biliyor muydun? '+EMP[myEmp].bil;
 $('bGo').disabled=myEmp<0;$('bGo').textContent=mode==='host'?'Oda kur':mode==='guest'?'Odaya katıl':'Devam';}
$('empGrid').addEventListener('click',ev=>{const b=ev.target.closest('.emp');if(!b)return;myEmp=+b.dataset.e;renderPick()});
$('bAi').onclick=()=>{$('diffRow').style.display='flex';$('joinBox').style.display='none'};
$('diffRow').addEventListener('click',ev=>{const b=ev.target.closest('[data-d]');if(!b)return;diff=+b.dataset.d;mode='ai';renderPick();show('pick')});
$('bHost').onclick=()=>{mode='host';renderPick();show('pick')};
$('bJoin').onclick=()=>{$('joinBox').style.display='grid';$('diffRow').style.display='none';$('codeIn').focus()};
$('bJoinGo').onclick=()=>{const c=$('codeIn').value.trim().toUpperCase();if(c.length<4){$('codeIn').focus();return}mode='guest';joinCode=c;renderPick();show('pick')};
$('codeIn').addEventListener('keydown',e=>{if(e.key==='Enter')$('bJoinGo').click()});
$('bBack').onclick=()=>show('menu');
$('bGo').onclick=()=>{if(myEmp<0)return;if(mode==='ai'){let e2=Math.floor(Math.random()*EMP.length);if(e2===myEmp)e2=(e2+1+Math.floor(Math.random()*5))%EMP.length;gEmps=[myEmp,e2];me=0;goArmy()}else if(mode==='host')hostRoom();else joinRoom()};
$('bLobBack').onclick=()=>{closeNet();show('menu')};
$('bArmyBack').onclick=()=>{closeNet();running=false;show('menu')};
$('bMenu').onclick=()=>{closeNet();running=false;show('menu')};
$('bAgain').onclick=()=>{if(mode==='ai')goArmy();else if(mode==='host'){if(conn&&conn.open){conn.send({t:'go',e:gEmps});goArmy()}else lost()}else if(conn&&conn.open){conn.send({t:'rematch'});$('bAgain').disabled=true;$('bAgain').textContent='Bekleniyor…'}else lost()};

// ---------- ordu kurma ----------
const ucost=(e,ty)=>Math.round(ROLE[ty].cost*(EMP[e].mod.cost||1));
const spent=(e,c)=>c.reduce((s,n,ty)=>s+n*ucost(e,ty),0);
function goArmy(){me=mode==='guest'?1:0;myArmy=null;foeArmy=null;running=false;phase='army';
 while(spent(myEmp,cnt)>BUD){const i=cnt.findLastIndex(n=>n>0);cnt[i]--}renderArmy();show('army')}
function renderArmy(){const CL=CMD[EMP[myEmp].id];if(cmdSel>=CL.length)cmdSel=0;
 $('cmdCards').innerHTML=CL.map((c,i)=>`<button style="text-align:left" class="emp${i===cmdSel?' sel':''}" data-c="${i}"><h3>${c.ad}</h3><p><b>Komutanlık:</b> ${c.bd}</p><p style="opacity:.8">${c.bil}</p></button>`).join('');
 const E=EMP[myEmp],sp=spent(myEmp,cnt),tot=cnt.reduce((a,b)=>a+b,0);
 $('budT').textContent=(BUD-sp)+' akçe kaldı · '+tot+' birlik';
 $('ucards').innerHTML=ROLE.slice(0,4).map((R,ty)=>`<div class="uc"><h3>${E.u[ty]}</h3><div class="r">${R.n} · ${R.N} asker · ${ucost(myEmp,ty)} akçe</div><p class="st">${R.d}</p><div class="cnt"><button data-a="-1" data-t="${ty}" aria-label="azalt">−</button><b>${cnt[ty]}</b><button data-a="1" data-t="${ty}" aria-label="artır">+</button></div></div>`).join('');
 $('bArmyGo').disabled=tot===0}
$('ucards').addEventListener('click',e=>{const b=e.target.closest('[data-a]');if(!b)return;const ty=+b.dataset.t,a=+b.dataset.a;const n=[...cnt];n[ty]=Math.max(0,n[ty]+a);
 if(a>0&&(spent(myEmp,n)>BUD||n.reduce((x,y)=>x+y,0)>MAXR))return;cnt=n;renderArmy()});
$('bArmyGo').onclick=()=>startDeploy();
$('cmdCards').addEventListener('click',e=>{const b=e.target.closest('[data-c]');if(!b)return;cmdSel=+b.dataset.c;renderArmy()});

// ---------- diziliş geometrisi ----------
const DEFC=[[12,6],[8,4],[5,4],[1,1],[4,4]],SP=[[10,11],[11,12],[17,20],[0,0],[17,20]];
function geo(ty,f){if(ty===3)return{c:1,r:1,dx:0,dy:0,w:40,d:30};const N=ty===4?8:ROLE[ty].N;let c=ty===4?4:(f|0)<=1?DEFC[ty][f|0]:Math.max(2,Math.min(N,f|0));const r=Math.ceil(N/c),dx=SP[ty][0],dy=SP[ty][1];
 return{c,r,dx,dy,w:(c-1)*dx+14,d:(r-1)*dy+14}}
const rad=u=>{const g=geo(u.ty,u.f);return u.ty===3?24:g.w*.35+g.d*.5};
function layout(list,side){const out=[],by=[[],[],[],[],[]];list.forEach(ty=>by[ty].push(ty));
 const X=x=>side?W-x:x,col=(ty,x,ys)=>ys.forEach(y=>out.push({ty,x:X(x),y,f:0}));
 const line=(n,gap,cy=450)=>Array.from({length:n},(_,i)=>cy+(i-(n-1)/2)*gap);
 const ni=by[0].length,iw=geo(0,0).w+16;let iy=line(Math.min(ni,7),iw);col(0,400,iy);if(ni>7)col(0,330,line(ni-7,iw));
 const nr=by[1].length;col(1,480,line(Math.min(nr,8),geo(1,0).w+18));if(nr>8)col(1,250,line(nr-8,geo(1,0).w+18));
 const nc=by[2].length,top=Math.max(110,450-(Math.min(ni,7)*iw)/2-80),bot=Math.min(790,450+(Math.min(ni,7)*iw)/2+80);
 for(let i=0;i<nc;i++)out.push({ty:2,x:X(360-Math.floor(i/2)*70),y:i%2?bot:top,f:0});
 col(3,180,line(by[3].length,130));
 if(by[4].length)out.push({ty:4,x:X(265),y:450,f:0});
 for(const u of out){u.y=Math.max(60,Math.min(840,u.y))}return out}
function clampZone(u,side){const z=ZONE[side];u.x=Math.max(z[0],Math.min(z[1],u.x));u.y=Math.max(60,Math.min(840,u.y))}

function startDeploy(){const list=[];cnt.forEach((n,ty)=>{for(let i=0;i<n;i++)list.push(ty)});list.push(4);
 D={regs:layout(list,me).map((u,i)=>({...u,id:i,a:me?Math.PI:0})),drag:null};sel=new Set();phase='deploy';
 S={t:0,r:[],pr:[],over:-1,p:[mkP(gEmps[0]),mkP(gEmps[1])],tot:[1,1]};
 $('nmMe').textContent=EMP[gEmps[me]].ad;$('nmFoe').textContent=EMP[gEmps[1-me]].ad;$('mid').textContent='Diziliş';
 $('ctlD').classList.add('on');$('ctlB').classList.remove('on');$('bReady').disabled=false;$('bReady').querySelector('.n').textContent='Savaşa hazırım';
 $('hint').textContent='Birlikleri tek tek sürükle ya da “Çizerek diz”e basıp haritada çizgi çiz: birlikler o çizgide sıralanır.';
 show('game');camSet=false;fit();hintFade();if(!running){running=true;last=performance.now();requestAnimationFrame(loop)}}
document.querySelectorAll('[data-df]').forEach(b=>b.onclick=()=>{const f=+b.dataset.df;for(const u of D.regs)if(!sel.size||sel.has(u.id)){u.f=f;clampZone(u,me)}});
$('bDef').onclick=()=>{const list=D.regs.map(u=>u.ty);D.regs=layout(list,me).map((u,i)=>({...u,id:i,a:me?Math.PI:0}));sel.clear()};
$('bReady').onclick=()=>{if(phase!=='deploy')return;myArmy={c:cmdSel,l:D.regs.map(u=>({ty:u.ty,x:Math.round(u.x),y:Math.round(u.y),f:u.f,a:+u.a.toFixed(2)}))};phase='wait';
 $('bReady').disabled=true;$('bReady').querySelector('.n').textContent='Rakip bekleniyor…';$('hint').textContent='Rakibin ordusunu diziyor…';
 if(mode==='ai'){foeArmy=aiArmy();startBattle()}else if(mode==='host'){if(foeArmy)startBattle()}else if(conn&&conn.open)conn.send({t:'army',l:myArmy.l,c:myArmy.c})};

// ---------- savaş mantığı ----------
function mkP(e,c=0){return{e,cmd:c,sp:25,buff:0,slow:0,sh:0,cl:0}}
let nid=1;
function mkReg(o,ty,x,y,f,el){const md=EMP[S.p[o].e].mod,R=ROLE[ty];let mh=R.mh*((md.hp||[])[ty]||1),dmg=R.dmg*((md.dmg||[])[ty]||1),sm=1;if(el){mh=1800;dmg=140}
 const cb=cmdOf(o).b;if(cb==='top'&&ty===3)dmg*=1.3;if(cb==='tufek'&&ty===1)dmg*=1.2;if(cb==='hp')mh*=1.1;if(cb==='atli'&&ty===2){dmg*=1.2;sm=1.1}if(cb==='piyade'&&ty===0)mh*=1.2;
 return{id:nid++,o,ty,x,y,a:o?Math.PI:0,f:f?1:0,hp:mh,mh,dmg,rng:R.rng+((md.rng||[])[ty]||0),spd:R.spd*((md.spd||[])[ty]||1)*sm,atk:R.atk,at:Math.random()*.5,ord:'hold',tx:x,ty2:y,tgt:0,st:0,el:el?1:0,mv:0,mt:0}}
function startBattle(){nid=1;const A=[me===0?myArmy:foeArmy,me===0?foeArmy:myArmy];
 const cl=o=>Math.max(0,Math.min(CMD[EMP[gEmps[o]].id].length-1,A[o].c|0));
 S={t:0,r:[],pr:[],over:-1,p:[mkP(gEmps[0],cl(0)),mkP(gEmps[1],cl(1))],tot:[0,0]};
 A.forEach((a,o)=>{let hc=0;const l=a.l.filter(u=>(u.ty|0)!==4).slice(0,MAXR);const c=a.l.find(u=>(u.ty|0)===4)||{ty:4,x:o?W-265:265,y:450};l.push(c);l.forEach(u=>{const ty=Math.max(0,Math.min(4,u.ty|0));const g={x:+u.x||0,y:+u.y||0};clampZone(g,o);const rg=mkReg(o,ty,g.x,g.y,u.f);if(isFinite(+u.a)&&u.a!==undefined)rg.a=+u.a;S.r.push(rg)})});
 S.tot=[0,1].map(o=>S.r.filter(r=>r.o===o).reduce((s,r)=>s+r.mh,0));
 if(mode==='ai')ai={t:2,go:[8,6,4][diff]};
 if(mode==='host'&&conn&&conn.open)conn.send({t:'start',e:gEmps,c:[S.p[0].cmd,S.p[1].cmd]});
 beginBattleView()}
function beginBattleView(){phase='battle';prevSp=[S.p[0].sp,S.p[1].sp];sfxStart();sel=new Set();marks=new Map();aim=false;puffs=[];lastIds=new Map();
 $('ctlD').classList.remove('on');$('ctlB').classList.add('on');buildGroups();
 const E=EMP[S.p[me].e];$('nmMe').textContent=cmdOf(me).ad;$('nmFoe').textContent=cmdOf(1-me).ad;$('spN').textContent=E.sp;$('bSp').title=E.spd;
 $('hint').textContent='Birliğine dokun, sonra haritada bir yere dokun: oraya yürür. Düşmana dokun: ona saldırır.';
 $('bAgain').disabled=false;$('bAgain').textContent=mode==='ai'?'Tekrar oyna':'Rövanş';
 banner(EMP[S.p[me].e].ad.split(' ')[0].toLocaleUpperCase('tr')+' – '+EMP[S.p[1-me].e].ad.split(' ')[0].toLocaleUpperCase('tr'),3000,'MEYDAN SAVAŞI');
show('game');camSet=false;fit();hintFade()}
function hintFade(){const h=$('hint');h.style.opacity=1;clearTimeout(hintFade.t);hintFade.t=setTimeout(()=>h.style.opacity=0,7000)}
const live=r=>!r.dead&&!r.st;
function lineSlots(list,A,B,side){const L=Math.hypot(B.x-A.x,B.y-A.y)||1,ux=(B.x-A.x)/L,uy=(B.y-A.y)/L,ex=side?-1:1;
 let n={x:-uy,y:ux};if(Math.abs(n.x)>=.25){if(n.x*ex<0)n={x:uy,y:-ux}}else{const my=(A.y+B.y)/2;if((450-my)*n.y<0)n={x:uy,y:-ux}}
 const ang=Math.atan2(n.y,n.x),k=list.length,seg=L/k;
 return [...list].sort((a,b)=>((a.x-A.x)*ux+(a.y-A.y)*uy)-((b.x-A.x)*ux+(b.y-A.y)*uy)).map((r,i)=>{
  let f=r.f;if(r.ty!==3&&r.ty!==4){const N=ROLE[r.ty].N;f=Math.max(2,Math.min(N,Math.round((seg-24)/SP[r.ty][0])+1))}
  const g=geo(r.ty,f),cx=A.x+ux*seg*(i+.5),cy=A.y+uy*seg*(i+.5);return{r,f,a:ang,x:cx-n.x*g.d/2,y:cy-n.y*g.d/2}})}
const auraR=o=>cmdOf(o).b==='moral'?330:240;
const inRiver=(x,y)=>Math.abs(x-RIVER(y))<32&&!BR.some(b=>Math.abs(y-b)<32);
function angTo(a,b){let d=b-a;while(d>Math.PI)d-=2*Math.PI;while(d<-Math.PI)d+=2*Math.PI;return d}
function hurt(T,d){if(T.dead)return;if(S.p[T.o].sh>0)d*=.5;T.hp-=d;if(T.hp<=0){T.hp=0;T.dead=1}}
function deal(r,T,contact){const p=S.p[r.o],g=geo(r.ty,r.f);let d=r.dmg*(p.buff>0?1.3:1)*MUL[r.ty][T.ty]*(.35+.65*r.hp/r.mh);
 if(r.ty===1&&contact)d*=.5;if(r.ty===1&&geo(1,r.f).r<=2)d*=1.15;if(T.ty!==3&&geo(T.ty,T.f).r>=3&&r.ty===2)d*=.7;
 const side=Math.abs(angTo(T.a,Math.atan2(r.y-T.y,r.x-T.x)));if(side>2.1)d*=1.6;else if(side>1.1)d*=1.3;
 if((r.ty===2||r.ty===4)&&r.mt>.8){d*=cmdOf(r.o).b==='hucum'?2.3:1.8}r.mt=0;
 const cm=S._cm&&S._cm[r.o];if(cm&&r!==cm&&Math.hypot(cm.x-r.x,cm.y-r.y)<auraR(r.o))d*=1.15;
 if(r.ty===3){for(const e of S.r)if(e.o!==r.o&&!e.dead&&Math.hypot(e.x-T.x,e.y-T.y)<80)hurt(e,e===T?d:d*.5)}else hurt(T,d);
 const fx=r.x+Math.cos(r.a)*g.d/2,fy=r.y+Math.sin(r.a)*g.d/2,tx=T.x+(Math.random()-.5)*30,ty=T.y+(Math.random()-.5)*30,mem=EMP[p.e].id==='mem';
 const k=contact&&r.ty!==3?4:r.ty===1?(mem?1:0):r.ty===3?(mem?5:2):4;
 for(let i=0;i<(k===0||k===1?3:1);i++)S.pr.push({a:k===4?[tx,ty]:[fx+(Math.random()-.5)*30,fy+(Math.random()-.5)*30],b:[tx+(Math.random()-.5)*20,ty+(Math.random()-.5)*20],k,t:-i*.06,life:[.15,.4,.6,0,.2,.7][k]})}
function step(dt){S.t+=dt;const CM=[0,1].map(o=>S.r.find(r=>r.o===o&&r.ty===4&&!r.dead));S._cm=CM;
 [0,1].forEach(o=>{if(!CM[o]&&!S.p[o].cl){S.p[o].cl=1;for(const r of S.r)if(r.o===o&&!r.st&&r.hp<r.mh*.5&&Math.random()<.5){r.st=1;r.tgt=0;r.ord='rout'}}});
 S.p.forEach(p=>{p.sp=Math.max(0,p.sp-dt);p.buff=Math.max(0,p.buff-dt);p.slow=Math.max(0,p.slow-dt);p.sh=Math.max(0,p.sh-dt)});
 for(const r of S.r){if(r.dead)continue;const p=S.p[r.o];r.at-=dt;r.mv=0;
  const spd=r.spd*(p.buff>0?1.35:1)*(p.slow>0?.5:1)*(r.ty!==3&&r.ty!==4&&geo(r.ty,r.f).r>=3?.85:1)*(inRiver(r.x,r.y)?.5:1);
  if(r.st){r.ch=1;const ex=r.o?W+90:-90;r.a=r.o?0:Math.PI;r.x+=(ex>r.x?1:-1)*spd*1.15*dt;r.mv=1;if(r.x<-80||r.x>W+80){r.dead=1;r.gone=1}continue}
  const rr=rad(r),melee=r.ty===0||r.ty===2;let near=null,nd=1e9,con=null,cd=1e9;
  for(const e of S.r){if(e.o===r.o||e.dead)continue;const d=Math.hypot(e.x-r.x,e.y-r.y)-rr-rad(e);if(!e.st&&d<nd){nd=d;near=e}if(d<=8&&d<cd){cd=d;con=e}}
  let T=r.tgt?S.r.find(e=>e.id===r.tgt&&!e.dead):null;if(r.tgt&&!T){r.tgt=0;if(r.ord==='charge'&&!near)r.ord='hold'}
  const ed=e=>Math.hypot(e.x-r.x,e.y-r.y)-rr-rad(e);let fight=null,to=null,contact=false;
  if(con&&!(r.ord==='move'&&!melee&&false)){fight=con;contact=true}
  else if(r.ord==='charge'){const X=T||near;if(X){if(!melee&&ed(X)<=r.rng)fight=X;else to=[X.x,X.y]}}
  else if(r.ord==='move'){to=[r.tx,r.ty2];if(Math.hypot(r.tx-r.x,r.ty2-r.y)<4){r.ord='hold';to=null}}
  else if(!melee&&near&&nd<=r.rng)fight=near;
  r.ch=Math.max(0,Math.min(1,(r.ch||0)+(contact?dt*(r.ty===2||r.ty===4?2:1.2):-dt*(to?.3:.18))));
  if(fight){r.a+=angTo(r.a,Math.atan2(fight.y-r.y,fight.x-r.x))*Math.min(1,dt*4);if(r.at<=0){r.at=r.atk*(p.slow>0?1.3:1);deal(r,fight,contact)}r.mt=0}
  else if(to){const dx=to[0]-r.x,dy=to[1]-r.y,L=Math.hypot(dx,dy)||1,s=Math.min(L,spd*dt);r.x+=dx/L*s;r.y+=dy/L*s;r.a+=angTo(r.a,Math.atan2(dy,dx))*Math.min(1,dt*5);r.mv=1;r.mt+=dt}
  else{r.mt=0;if(r.fa!=null&&(!near||nd>260))r.a+=angTo(r.a,r.fa)*Math.min(1,dt*4);else if(near)r.a+=angTo(r.a,Math.atan2(near.y-r.y,near.x-r.x))*Math.min(1,dt*1.5)}
  const aura=CM[r.o]&&r.ty!==4&&Math.hypot(CM[r.o].x-r.x,CM[r.o].y-r.y)<auraR(r.o),rm=(aura?.4:1)*(S.p[r.o].cl?2.2:1),lim=S.p[r.o].cl?.45:.3;
  if(r.ty!==4&&!r.st&&(r.hp<r.mh*.12||(r.hp<r.mh*lim&&Math.random()<dt*(r.el?.12:.35)*rm))){r.st=1;r.tgt=0;r.ord='rout'}}
 for(let i=0;i<S.r.length;i++)for(let j=i+1;j<S.r.length;j++){const a=S.r[i],b=S.r[j];if(a.dead||b.dead||a.st||b.st)continue;
  const dx=b.x-a.x,dy=b.y-a.y,d=Math.hypot(dx,dy)||1,m=rad(a)+rad(b)-(a.o===b.o?14:0);if(d<m){const push=(m-d)/2,ux=dx/d,uy=dy/d;a.x-=ux*push;a.y-=uy*push;b.x+=ux*push;b.y+=uy*push}}
 for(const r of S.r)if(!r.st){r.x=Math.max(20,Math.min(W-20,r.x));r.y=Math.max(30,Math.min(H-30,r.y))}
 S.r=S.r.filter(r=>!r.dead||false);for(const q of S.pr)q.t+=dt;S.pr=S.pr.filter(q=>q.t<q.life);
 const act0=S.r.some(r=>r.o===0&&!r.st),act1=S.r.some(r=>r.o===1&&!r.st);
 if(S.over<0&&(!act0||!act1))S.over=!act1?0:1}
function special(pi,x,y){const p=S.p[pi],id=EMP[p.e].id,X=pi?W-60:60;
 if(id==='osm')p.buff=10;else if(id==='saf')S.r.push(mkReg(pi,2,X,450,0));else if(id==='leh')S.r.push(mkReg(pi,2,X,450,0,1));
 else if(id==='hab'){p.sh=8;for(const r of S.r)if(r.o===pi&&!r.st)r.hp=Math.min(r.mh,r.hp+r.mh*.2)}
 else if(id==='rus')S.p[1-pi].slow=10;
 else if(id==='mem'){for(const r of S.r)if(r.o!==pi&&Math.hypot(r.x-x,r.y-y)<130)hurt(r,260);for(let k=0;k<26;k++){const tx=x+(Math.random()-.5)*220,ty=y+(Math.random()-.5)*220;S.pr.push({a:[tx-80,ty-260],b:[tx,ty],k:1,t:-Math.random()*.4,life:.55})}}
 if(S.r.length&&(id==='saf'||id==='leh'))S.tot[pi]+=S.r[S.r.length-1].mh}
function act(pi,c){if(!S||S.over>=0||phase!=='battle')return;const own=(c.ids||[]).map(i=>S.r.find(r=>r.id===i&&r.o===pi&&!r.dead&&!r.st)).filter(Boolean);
 if(c.c==='mv'&&own.length){const cx=own.reduce((s,r)=>s+r.x,0)/own.length,cy=own.reduce((s,r)=>s+r.y,0)/own.length;
  for(const r of own){r.ord='move';r.tgt=0;r.fa=null;r.tx=Math.max(20,Math.min(W-20,c.x+(r.x-cx)));r.ty2=Math.max(30,Math.min(H-30,c.y+(r.y-cy)))}}
 else if(c.c==='at'){const T=S.r.find(r=>r.id===c.tid&&r.o!==pi&&!r.dead);if(T)for(const r of own){r.ord='charge';r.tgt=T.id;r.fa=null}}
 else if(c.c==='ch')for(const r of own){r.ord='charge';r.tgt=0}
 else if(c.c==='st')for(const r of own){r.ord='hold';r.tgt=0}
 else if(c.c==='fm')for(const r of own)r.f=c.f?1:0;
 else if(c.c==='ln'&&own.length&&isFinite(c.ax+c.ay+c.bx+c.by)){for(const q of lineSlots(own,{x:c.ax,y:c.ay},{x:c.bx,y:c.by},pi)){const r=q.r;r.ord='move';r.tgt=0;r.tx=Math.max(20,Math.min(W-20,q.x));r.ty2=Math.max(30,Math.min(H-30,q.y));if(r.ty!==3&&r.ty!==4)r.f=q.f;r.fa=q.a}}
 else if(c.c==='sp'){const p=S.p[pi];if(p.sp>0)return;p.sp=EMP[p.e].cd;special(pi,+c.x||800,+c.y||450)}}

// ---------- yapay zekâ ----------
function aiArmy(){const e=gEmps[1],b=[1150,1500,1850][diff],c=[0,0,0,0];let left=b;const w=[.4,.26,.21,.13];
 while(c.reduce((a,x)=>a+x,0)<MAXR){let r=Math.random(),ty=0;for(;ty<3;ty++){if(r<w[ty])break;r-=w[ty]}if(ucost(e,ty)>left){const ch=[0,1,2,3].find(t=>ucost(e,t)<=left);if(ch==null)break;ty=ch}c[ty]++;left-=ucost(e,ty)}
 const list=[];c.forEach((n,ty)=>{for(let i=0;i<n;i++)list.push(ty)});const L=layout(list,1);if(Math.random()<.5)L.forEach(u=>{if(u.ty===0&&c[2]===0)u.f=1;u.a=Math.PI});L.push({ty:4,x:W-265,y:450,f:0});return{c:Math.floor(Math.random()*CMD[EMP[e].id].length),l:L}}
function aiStep(dt){ai.t-=dt;if(ai.t>0||S.over>=0)return;ai.t=[1.4,.9,.6][diff];const P=1,p=S.p[P],id=EMP[p.e].id,mine=S.r.filter(r=>r.o===P&&!r.st),foes=S.r.filter(r=>r.o!==P&&!r.st);if(!foes.length)return;
 if(p.sp<=0&&S.t>10){const cx=foes.reduce((s,r)=>s+r.x,0)/foes.length,cy=foes.reduce((s,r)=>s+r.y,0)/foes.length;const ok=id==='hab'?mine.some(r=>r.hp<r.mh*.6):true;if(ok)act(P,{c:'sp',x:cx,y:cy})}
 const soft=foes.filter(r=>r.ty===1||r.ty===3);
 for(const r of mine){if(r.ord==='move')continue;
  if(r.ty===4){const n=foes.reduce((a,b)=>Math.hypot(b.x-r.x,b.y-r.y)<Math.hypot(a.x-r.x,a.y-r.y)?b:a);if(Math.hypot(n.x-r.x,n.y-r.y)<190&&r.tgt!==n.id)act(P,{c:'at',ids:[r.id],tid:n.id});else if(S.t>ai.go+25&&r.ord!=='charge')act(P,{c:'ch',ids:[r.id]});continue}
  if(r.ty===2&&S.t>ai.go*.6){const T=(soft.length?soft:foes).reduce((a,b)=>Math.hypot(b.x-r.x,b.y-r.y)<Math.hypot(a.x-r.x,a.y-r.y)?b:a);if(r.tgt!==T.id)act(P,{c:'at',ids:[r.id],tid:T.id})}
  else if(r.ty===0&&S.t>ai.go&&r.ord!=='charge')act(P,{c:'ch',ids:[r.id]});
  else if(r.ty===1&&S.t>ai.go+6&&r.ord!=='charge'&&!foes.some(f=>Math.hypot(f.x-r.x,f.y-r.y)<r.rng+60))act(P,{c:'ch',ids:[r.id]})}}

// ---------- ağ ----------
function loadPeer(){if(window.Peer)return Promise.resolve();const srcs=['https://unpkg.com/peerjs@1.5.4/dist/peerjs.min.js','https://cdn.jsdelivr.net/npm/peerjs@1.5.4/dist/peerjs.min.js'];
 return new Promise((res,rej)=>{let i=0;const tryN=()=>{if(i>=srcs.length)return rej();const s=document.createElement('script');s.src=srcs[i++];s.onload=()=>window.Peer?res():tryN();s.onerror=tryN;document.head.appendChild(s)};tryN()})}
function lobby(t,html,err=''){$('lobT').textContent=t;$('lobBody').innerHTML=html;$('lobErr').textContent=err;show('lobby')}
function closeNet(){try{conn&&conn.close()}catch(e){}try{peer&&peer.destroy()}catch(e){}conn=null;peer=null}
function genCode(){const a='ABCDEFGHJKLMNPQRSTUVWXYZ23456789';let s='';for(let i=0;i<5;i++)s+=a[Math.floor(Math.random()*a.length)];return s}
let roomCode='';document.addEventListener('click',ev=>{if(ev.target.id==='bCopy'){navigator.clipboard?.writeText(roomCode).then(()=>ev.target.textContent='Kopyalandı').catch(()=>{})}});
async function hostRoom(){closeNet();lobby('Oda kuruluyor','<div class="spin"></div>');
 try{await loadPeer()}catch(e){lobby('Bağlantı kurulamadı','','Online oyun kütüphanesi yüklenemedi. İnternet bağlantını kontrol et.');return}
 roomCode=genCode();peer=new Peer('saltanat-oyun-'+roomCode.toLowerCase());
 peer.on('open',()=>lobby('Odan hazır',`<p>Bu kodu arkadaşına gönder:</p><div class="code">${roomCode}</div><button class="b alt" id="bCopy">Kodu kopyala</button><div class="spin"></div><p class="note">Arkadaşın “Arkadaşının odasına katıl” deyip bu kodu yazınca ikiniz de ordunuzu kurarsınız.</p>`));
 peer.on('connection',c=>{if(conn&&conn.open){c.close();return}conn=c;c.on('data',onData);c.on('close',lost);c.on('error',lost)});
 peer.on('error',e=>{if(e.type==='unavailable-id')hostRoom();else lobby('Bağlantı hatası','','Oda kurulamadı ('+e.type+'). Tekrar dene.')})}
async function joinRoom(){closeNet();lobby('Odaya bağlanılıyor','<div class="spin"></div>');
 try{await loadPeer()}catch(e){lobby('Bağlantı kurulamadı','','Online oyun kütüphanesi yüklenemedi.');return}
 peer=new Peer();
 peer.on('open',()=>{conn=peer.connect('saltanat-oyun-'+joinCode.toLowerCase(),{reliable:true});
  conn.on('open',()=>{conn.send({t:'pick',e:myEmp});lobby('Bağlandın','<div class="spin"></div>')});conn.on('data',onData);conn.on('close',lost);conn.on('error',lost)});
 peer.on('error',e=>{lobby('Oda bulunamadı','',e.type==='peer-unavailable'?'Bu kodla bir oda yok. Kodu kontrol et ya da arkadaşının odası açık mı bak.':'Bağlantı hatası ('+e.type+').')})}
function lost(){if(!mode||mode==='ai')return;if(phase==='battle'&&S&&S.over<0){showEnd(-2)}else if($('lobby').classList.contains('on'))$('lobErr').textContent='Bağlantı koptu.';else if($('end').classList.contains('on')){$('bAgain').disabled=true;$('bAgain').textContent='Rakip ayrıldı'}else showEnd(-2)}
function onData(d){if(!d||typeof d!=='object')return;
 if(mode==='host'){if(d.t==='pick'){gEmps=[myEmp,Math.max(0,Math.min(EMP.length-1,d.e|0))];conn.send({t:'go',e:gEmps});goArmy()}
  else if(d.t==='army'&&Array.isArray(d.l)){foeArmy={l:d.l,c:d.c|0};if(phase==='wait'&&myArmy)startBattle()}
  else if(d.t==='cmd'&&d.c)act(1,d.c);else if(d.t==='rematch'){conn.send({t:'go',e:gEmps});goArmy()}}
 else if(mode==='guest'){if(d.t==='go'){gEmps=d.e;goArmy()}else if(d.t==='start'){gEmps=d.e;const c=d.c||[0,0];S={t:0,r:[],pr:[],over:-1,p:[mkP(gEmps[0],c[0]|0),mkP(gEmps[1],c[1]|0)],tot:[1,1]};beginBattleView()}else if(d.t==='s'&&phase==='battle')applySnap(d)}}
function snap(){return{t:'s',r:S.r.map(r=>[r.id,r.o,r.ty,Math.round(r.x),Math.round(r.y),Math.round(r.a*100),Math.round(r.hp),Math.round(r.mh),r.f,r.st,r.el,r.mv,+(r.ch||0).toFixed(2)]),
 p:S.p.map(p=>[+p.sp.toFixed(1),+p.buff.toFixed(1),+p.slow.toFixed(1),+p.sh.toFixed(1),p.cl]),pr:S.pr.map(q=>[q.a[0]|0,q.a[1]|0,q.b[0]|0,q.b[1]|0,q.k,+q.t.toFixed(2),q.life]),o:S.over,tot:S.tot.map(Math.round)}}
function applySnap(d){const old=new Map(S.r.map(r=>[r.id,r]));
 S.r=d.r.map(a=>{const o=old.get(a[0]);const r=o||{id:a[0],x:a[3],y:a[4],a:a[5]/100};Object.assign(r,{o:a[1],ty:a[2],nx:a[3],ny:a[4],na:a[5]/100,hp:a[6],mh:a[7],f:a[8],st:a[9],el:a[10],mv:a[11],ch:a[12]||0});return r});
 d.p.forEach((a,i)=>Object.assign(S.p[i],{sp:a[0],buff:a[1],slow:a[2],sh:a[3],cl:a[4]||0}));
 S.pr=d.pr.map(a=>({a:[a[0],a[1]],b:[a[2],a[3]],k:a[4],t:a[5],life:a[6]}));S.tot=d.tot;if(d.o>=0&&S.over<0)S.over=d.o}
function send(c){if(mode==='guest'){if(conn&&conn.open)conn.send({t:'cmd',c})}else act(me,c)}

// ---------- çizim ----------
const cv=$('cv'),ctx=cv.getContext('2d');let dpr=1,cw=0,ch=0,s0=1,cam={x:0,y:0,z:1},camSet=false;
function clampCam(){const s=s0*cam.z,vw=cw/s,vh=ch/s;cam.x=vw>=W?(W-vw)/2:Math.max(0,Math.min(W-vw,cam.x));cam.y=vh>=H?(H-vh)/2:Math.max(0,Math.min(H-vh,cam.y))}
function camHome(){const cover=Math.max(cw/W,ch/H)/s0;cam.z=ch<560?Math.min(cover,2.2):1;const s=s0*cam.z;const z=ZONE[me];cam.x=(me?W-(z[0]+z[1])/2:(z[0]+z[1])/2)-cw/s/2;cam.y=(H-ch/s)/2;clampCam()}
function fit(){const r=$('wrap').getBoundingClientRect();if(!r.width)return;cw=r.width;ch=r.height;dpr=Math.min(2,window.devicePixelRatio||1);s0=Math.min(cw/W,ch/H);
 cv.style.width=cw+'px';cv.style.height=ch+'px';cv.width=Math.round(cw*dpr);cv.height=Math.round(ch*dpr);if(!camSet){camSet=true;camHome()}else clampCam()}
function zoomAt(f,px,py){const s=s0*cam.z,vx=px/s+cam.x,vy=py/s+cam.y;cam.z=Math.max(1,Math.min(5,cam.z*f));const s2=s0*cam.z;cam.x=vx-px/s2;cam.y=vy-py/s2;clampCam()}
new ResizeObserver(fit).observe($('wrap'));
function sancak(id,x,y,t,s=1){ctx.strokeStyle='#3b2616';ctx.lineWidth=2*s;ctx.beginPath();ctx.moveTo(x,y);ctx.lineTo(x,y-26*s);ctx.stroke();flag(ctx,id,x,y-26*s,18*s,12*s,t)}
const fr=v=>{const q=Math.sin(v)*43758.5453;return q-Math.floor(q)};
function scat(r,g,k,x,y,t){const ch=r.ch||0;if(ch<.01)return[x,y];const m=r.st?1.7:1,h1=fr(r.id*7.13+k*1.37),h2=fr(r.id*3.71+k*2.93),h3=fr(r.id*1.9+k*5.1);
 const sx=((h1-.5)*g.d*1.9+g.d*.35*(r.st?-1:1)+Math.sin(t*(2+h3*3)+k)*5)*m,sy=((h2-.5)*g.w*1.15+Math.cos(t*(2+h1*3)+k)*5)*m;return[x+(sx-x)*ch,y+(sy-y)*ch]}
function drawReg(r,t,o){const E=EMP[S.p[r.o].e],g=geo(r.ty,r.f),mine=r.o===me,isSel=o.sel;
 const col=r.el?'#f4efe4':E.c,edge=shade(E.id==='hab'?'#f2c200':E.c,E.id==='hab'?0:-.45),hi=shade(col,.35);
 ctx.save();ctx.translate(r.x,r.y);ctx.rotate(r.a);if(r.st)ctx.globalAlpha=.55;
 const pa=.26*(1-.75*(r.ch||0));ctx.fillStyle=r.st?'rgba(120,120,120,.15)':mine?`rgba(59,139,255,${pa})`:`rgba(229,72,77,${pa})`;ctx.beginPath();ctx.roundRect(-g.d/2-4,-g.w/2-4,g.d+8,g.w+8,8);ctx.fill();
 if(isSel){ctx.strokeStyle='#ffd75a';ctx.lineWidth=3;ctx.stroke()}else if(S.p[r.o].buff>0){ctx.strokeStyle='rgba(255,210,80,.8)';ctx.lineWidth=2;ctx.stroke()}
 if(S.p[r.o].slow>0){ctx.fillStyle='rgba(190,225,255,.35)';ctx.fill()}
 const dot=(x,y,rr)=>{ctx.fillStyle='rgba(0,0,0,.3)';ctx.beginPath();ctx.arc(x+1.2,y+1.6,rr,0,7);ctx.fill();ctx.fillStyle=col;ctx.beginPath();ctx.arc(x,y,rr,0,7);ctx.fill();ctx.strokeStyle=edge;ctx.lineWidth=1.2;ctx.stroke();ctx.fillStyle=hi;ctx.beginPath();ctx.arc(x-rr*.3,y-rr*.35,rr*.35,0,7);ctx.fill()};
 if(r.ty===4){const n=Math.max(1,Math.ceil(7*r.hp/r.mh));const P=[[10,-26],[10,26],[-10,-26],[-10,26],[10,-9],[-10,-9],[-10,9]];
  if(o.sel||!S._cmHide){ctx.strokeStyle='rgba(255,215,90,.25)';ctx.setLineDash([5,7]);ctx.lineWidth=2;ctx.beginPath();ctx.arc(0,0,auraR(r.o),0,7);ctx.stroke();ctx.setLineDash([])}
  const star=(x,y,R,c,ed)=>{const pts=k=>{ctx.beginPath();for(let i=0;i<10;i++){const an=-Math.PI/2+i*Math.PI/5,rr=i%2?R*.45:R;ctx.lineTo(x+k+Math.cos(an)*rr,y+k+Math.sin(an)*rr)}ctx.closePath()};
   pts(1.5);ctx.fillStyle='rgba(0,0,0,.35)';ctx.fill();pts(0);ctx.fillStyle=c;ctx.fill();ctx.strokeStyle=ed;ctx.lineWidth=1.4;ctx.stroke()};
  P.slice(0,n).forEach(([x,y],k)=>{[x,y]=scat(r,{d:60,w:70},k,x,y,t);star(x,y,7,'#3fbf5a','#1d5e2a')});
  star(4,0,15,'#ffd23f','#8a5a00');ctx.fillStyle='#fff8';ctx.beginPath();ctx.arc(1,-4,2.5,0,7);ctx.fill()}
 else if(r.ty===3){ctx.fillStyle=E.id==='osm'?'#b08a3a':'#2b2b2b';ctx.beginPath();ctx.roundRect(-8,-5,30,10,3);ctx.fill();ctx.fillStyle='#6b4426';ctx.fillRect(-10,-9,8,18);
  const n=Math.ceil(3*r.hp/r.mh);[[-16,-10],[-18,2],[-15,12]].slice(0,n).forEach(([x,y])=>dot(x,y,4.5))}
 else{const N=g.c*g.r,alive=Math.max(1,Math.ceil(Math.min(N,ROLE[r.ty].N)*r.hp/r.mh));let k=0;
  for(let row=0;row<g.r;row++)for(let c=0;c<g.c;c++){if(k>=alive||k>=ROLE[r.ty].N){k++;continue}k++;
   let x=(g.r-1)*g.dy/2-row*g.dy+(r.mv?Math.sin(t*9+r.id+k)*.8:0),y=(c-(g.c-1)/2)*g.dx;[x,y]=scat(r,g,k,x,y,t);
   if(r.ty===2){ctx.fillStyle='rgba(0,0,0,.3)';ctx.beginPath();ctx.ellipse(x+1,y+2,10,5,0,0,7);ctx.fill();ctx.fillStyle=r.el?'#e9e1d2':'#6b4426';ctx.beginPath();ctx.ellipse(x,y,10,5,0,0,7);ctx.fill();dot(x+1,y,4.4)}
   else dot(x,y,r.ty===1?4.2:4.6)}}
 ctx.restore();
 if(!r.st)sancak(E.id,r.x-Math.cos(r.a)*(g.d/2+6),r.y-Math.sin(r.a)*(g.d/2+6)+8,t,r.ty===4?1.6:.9);
 else{ctx.fillStyle='#fff';ctx.fillRect(r.x-2,r.y-30,14,9)}}
let puffs=[],lastIds=new Map();
function worldPt(e){const B=cv.getBoundingClientRect(),s=s0*cam.z;let x=(e.clientX-B.left)/s+cam.x,y=(e.clientY-B.top)/s+cam.y;if(me===1)x=W-x;return{x,y}}
function draw(t,dt){ctx.setTransform(1,0,0,1,0,0);ctx.fillStyle='#120709';ctx.fillRect(0,0,cv.width,cv.height);const s=s0*cam.z*dpr;ctx.setTransform(s,0,0,s,-cam.x*s,-cam.y*s);if(me===1){ctx.translate(W,0);ctx.scale(-1,1)}
 ctx.drawImage(bg,0,0);
 if(phase==='deploy'||phase==='wait'){const z=ZONE[me];ctx.fillStyle='rgba(90,160,255,.12)';ctx.fillRect(z[0]-30,30,z[1]-z[0]+60,H-60);ctx.strokeStyle='rgba(90,160,255,.6)';ctx.setLineDash([10,8]);ctx.lineWidth=2;ctx.strokeRect(z[0]-30,30,z[1]-z[0]+60,H-60);ctx.setLineDash([]);
  const save=S.r;S.r=D.regs;for(const u of D.regs){u.o=me;u.hp=u.mh=1;drawReg(u,t,{sel:sel.has(u.id)})}S.r=save}
 else{const now=new Map(S.r.map(r=>[r.id,r]));for(const [id,r] of lastIds)if(!now.has(id))puffs.push({x:r.x,y:r.y,t:0});lastIds=new Map(S.r.map(r=>[r.id,{x:r.x,y:r.y}]));
  for(const [id,m] of marks){const r=now.get(id);if(!r||r.st||Math.hypot(r.x-m[0],r.y-m[1])<10){marks.delete(id);continue}if(sel.has(id)){ctx.strokeStyle='rgba(255,215,90,.6)';ctx.setLineDash([6,6]);ctx.lineWidth=2;ctx.beginPath();ctx.moveTo(r.x,r.y);ctx.lineTo(m[0],m[1]);ctx.stroke();ctx.setLineDash([]);ctx.fillStyle='#ffd75a';ctx.beginPath();ctx.arc(m[0],m[1],5,0,7);ctx.fill()}}
  for(const r of [...S.r].sort((a,b)=>a.y-b.y))drawReg(r,t,{sel:sel.has(r.id)});
  for(const q of S.pr){if(q.t<0)continue;const f=Math.min(1,q.t/q.life),x=q.a[0]+(q.b[0]-q.a[0])*f,y=q.a[1]+(q.b[1]-q.a[1])*f-(q.k===2||q.k===5?Math.sin(f*Math.PI)*60:0);
   if(q.k===0){ctx.strokeStyle=`rgba(255,230,120,${1-f})`;ctx.lineWidth=1.5;ctx.beginPath();ctx.moveTo(q.a[0],q.a[1]);ctx.lineTo(q.b[0],q.b[1]);ctx.stroke();ctx.fillStyle=`rgba(230,230,225,${.6*(1-f)})`;ctx.beginPath();ctx.arc(q.a[0],q.a[1],5+f*10,0,7);ctx.fill()}
   else if(q.k===1){const a=Math.atan2(q.b[1]-q.a[1],q.b[0]-q.a[0]);ctx.strokeStyle='#2a1e12';ctx.lineWidth=1.6;ctx.beginPath();ctx.moveTo(x-Math.cos(a)*9,y-Math.sin(a)*9);ctx.lineTo(x,y);ctx.stroke()}
   else if(q.k===2||q.k===5){ctx.fillStyle=q.k===5?'#8a7a66':'#1d1d1d';ctx.beginPath();ctx.arc(x,y,q.k===5?7:5,0,7);ctx.fill();if(f>.88){ctx.fillStyle='rgba(255,170,70,.6)';ctx.beginPath();ctx.arc(q.b[0],q.b[1],34,0,7);ctx.fill();ctx.fillStyle='rgba(120,110,95,.5)';ctx.beginPath();ctx.arc(q.b[0],q.b[1]-10,24,0,7);ctx.fill()}}
   else if(q.k===4){ctx.strokeStyle=`rgba(255,255,255,${1-f})`;ctx.lineWidth=2;ctx.beginPath();ctx.moveTo(x-6,y-6);ctx.lineTo(x+6,y+6);ctx.moveTo(x+6,y-6);ctx.lineTo(x-6,y+6);ctx.stroke()}}
  for(const p of puffs){p.t+=dt;ctx.fillStyle=`rgba(200,190,170,${.6*(1-p.t/.8)})`;ctx.beginPath();ctx.arc(p.x,p.y-p.t*20,12+p.t*40,0,7);ctx.fill()}puffs=puffs.filter(p=>p.t<.8);
  if(S.p[0].sh>0||S.p[1].sh>0)for(const r of S.r)if(S.p[r.o].sh>0&&!r.st){ctx.strokeStyle='rgba(140,200,255,.7)';ctx.lineWidth=2;ctx.beginPath();ctx.arc(r.x,r.y,rad(r)+6,0,7);ctx.stroke()}
  if(S.p[0].slow>0||S.p[1].slow>0){ctx.fillStyle='rgba(255,255,255,.85)';for(let i=0;i<80;i++){const x=(i*233+t*40*(1+i%3))%W,y=(i*97+t*70*(1+i%2))%H;ctx.fillRect(x,y,3,3)}}
  if(aim){ctx.strokeStyle='rgba(255,120,80,.9)';ctx.lineWidth=3;ctx.setLineDash([8,6]);ctx.beginPath();ctx.arc(aimPt.x,aimPt.y,130,0,7);ctx.stroke();ctx.setLineDash([])}}
 if(gest&&gest.mode==='line'&&Math.hypot(gest.B.x-gest.A.x,gest.B.y-gest.A.y)>30){const list=lineTargets();ctx.strokeStyle='#ffd75a';ctx.lineWidth=4;ctx.setLineDash([12,8]);ctx.beginPath();ctx.moveTo(gest.A.x,gest.A.y);ctx.lineTo(gest.B.x,gest.B.y);ctx.stroke();ctx.setLineDash([]);
  for(const q of lineSlots(list,gest.A,gest.B,me)){const g=geo(q.r.ty,q.f);ctx.save();ctx.translate(q.x,q.y);ctx.rotate(q.a);ctx.fillStyle='rgba(255,215,90,.25)';ctx.strokeStyle='rgba(255,215,90,.8)';ctx.lineWidth=2;ctx.beginPath();ctx.roundRect(-g.d/2-4,-g.w/2-4,g.d+8,g.w+8,6);ctx.fill();ctx.stroke();ctx.beginPath();ctx.moveTo(g.d/2+4,0);ctx.lineTo(g.d/2+16,0);ctx.stroke();ctx.restore()}}
 if(phase==='battle')sfxScan();
 embers(t,dt)}

// ---------- ses efektleri (Web Audio ile üretilir, dosya yok) ----------
let AC=null,master=null,NB=null,amb=null,muted=false;try{muted=localStorage.getItem('saltanat-ses')==='0'}catch(e){}
function au(){if(!AC){try{AC=new(window.AudioContext||window.webkitAudioContext)();master=AC.createGain();master.gain.value=muted?0:.7;master.connect(AC.destination);
 NB=AC.createBuffer(1,AC.sampleRate*2,AC.sampleRate);const d=NB.getChannelData(0);for(let i=0;i<d.length;i++)d[i]=Math.random()*2-1}catch(e){AC=null}}
 if(AC&&AC.state==='suspended')AC.resume().catch(()=>{});return AC}
addEventListener('pointerdown',()=>au(),true);addEventListener('keydown',()=>au(),true);
function nz(dur,freq,q,vol,type='bandpass',delay=0,f2){if(!au()||muted)return;const t0=AC.currentTime+delay,s=AC.createBufferSource(),f=AC.createBiquadFilter(),g=AC.createGain();s.buffer=NB;f.type=type;f.frequency.setValueAtTime(freq,t0);if(f2)f.frequency.exponentialRampToValueAtTime(f2,t0+dur);f.Q.value=q;
 g.gain.setValueAtTime(.0001,t0);g.gain.exponentialRampToValueAtTime(vol,t0+.008);g.gain.exponentialRampToValueAtTime(.0001,t0+dur);s.connect(f);f.connect(g);g.connect(master);s.start(t0,Math.random()*1.5);s.stop(t0+dur+.05)}
function tn(freq,dur,vol,type='sine',delay=0,to,att=.008,lp){if(!au()||muted)return;const t0=AC.currentTime+delay,o=AC.createOscillator(),g=AC.createGain();o.type=type;o.frequency.setValueAtTime(freq,t0);if(to)o.frequency.exponentialRampToValueAtTime(to,t0+dur);
 g.gain.setValueAtTime(.0001,t0);g.gain.exponentialRampToValueAtTime(vol,t0+att);g.gain.exponentialRampToValueAtTime(.0001,t0+dur);let n=o;if(lp){const f=AC.createBiquadFilter();f.type='lowpass';f.frequency.value=lp;o.connect(f);n=f}n.connect(g);g.connect(master);o.start(t0);o.stop(t0+dur+.05)}
const SFX={
 musket:()=>{const v=.25+Math.random()*.15;nz(.12,2500,.6,v,'lowpass');nz(.45,350,.9,v*.6,'lowpass')},
 arrow:()=>nz(.22,2600+Math.random()*900,4,.07,'bandpass',0,1200),
 cannon:()=>{tn(75,.9,.6,'sine',0,28);nz(1.1,260,.7,.55,'lowpass',0,60);nz(.15,1500,.5,.3,'lowpass')},
 stone:()=>{tn(130,.35,.35,'triangle',0,55);nz(.35,500,1,.3,'lowpass')},
 clang:()=>{const f=1700+Math.random()*900;tn(f,.18,.07,'triangle');tn(f*1.47,.12,.04,'square');nz(.05,4500,1.5,.12,'highpass')},
 click:()=>{tn(180,.09,.25,'sine',0,90);nz(.05,900,1,.08,'lowpass')},
 drum:(d=0,v=.55)=>{tn(115,.3,v,'sine',d,52);nz(.09,900,1,v*.35,'lowpass',d)},
 horn:(notes,v=.16)=>notes.forEach(([f,d,dl])=>{tn(f,d,v,'sawtooth',dl,null,.06,1300);tn(f*2,d,v*.25,'sawtooth',dl,null,.06,1800)}),
 gallop:(n=10)=>{for(let i=0;i<n;i++){const d=i*.16+(i%2)*.05;nz(.07,400,1.2,.18,'lowpass',d)}},
 wind:()=>{nz(2.2,400,.8,.22,'bandpass',0,1400);nz(2.4,900,.6,.12,'bandpass',.3,300)}};
const lastS={};function play(k,gap){const n=performance.now();if(lastS[k]&&n-lastS[k]<gap)return;lastS[k]=n;SFX[k]()}
const seenP=new Map();let seenClean=0;
function sfxScan(){if(muted||!AC)return;const now=performance.now();
 for(const q of S.pr){if(q.t<0)continue;const key=q.a[0]+','+q.a[1]+','+q.b[0]+','+q.b[1]+','+q.k;if(seenP.has(key))continue;seenP.set(key,now);
  if(q.k===0)play('musket',45);else if(q.k===1)play('arrow',60);else if(q.k===2)play('cannon',140);else if(q.k===5)play('stone',140);else if(q.k===4)play('clang',55)}
 if(now-seenClean>1000){seenClean=now;for(const [k,t] of seenP)if(now-t>3000)seenP.delete(k)}}
function sfxSpecial(id){if(id==='osm'){for(let i=0;i<10;i++)SFX.drum(i*.32,i%4===0?.7:.45);SFX.horn([[587,.3,0],[659,.3,.32],[587,.3,.64],[523,.3,.96],[587,.6,1.28]],.12)}
 else if(id==='saf'||id==='leh'){SFX.gallop(14);SFX.horn([[392,.25,0],[523,.5,.25]])}
 else if(id==='mem'){for(let i=0;i<14;i++)setTimeout(()=>SFX.arrow(),i*45)}
 else if(id==='hab')SFX.horn([[262,.4,0],[392,.8,.4]],.18);
 else if(id==='rus')SFX.wind()}
function sfxStart(){SFX.horn([[220,.5,0],[330,1,.5]],.18);for(let i=0;i<4;i++)SFX.drum(1.6+i*.35)}
function sfxEnd(win){if(win)SFX.horn([[392,.25,0],[523,.25,.25],[659,.25,.5],[784,.9,.75]],.15);else SFX.horn([[330,.5,0],[294,.5,.5],[247,1.2,1]],.15)}
function ambSet(level){if(!au()||!NB)return;if(!amb){const s=AC.createBufferSource(),f=AC.createBiquadFilter(),g=AC.createGain();s.buffer=NB;s.loop=true;f.type='bandpass';f.frequency.value=650;f.Q.value=.6;g.gain.value=0;s.connect(f);f.connect(g);g.connect(master);s.start();amb={g}}
 amb.g.gain.setTargetAtTime(muted?0:level,AC.currentTime,.4)}
let prevSp=[0,0];
function sfxTick(){if(phase!=='battle'||!S)return;const fighting=S.r.filter(r=>(r.ch||0)>.3).length;ambSet(Math.min(.22,fighting*.025));
 [0,1].forEach(o=>{const p=S.p[o];if(p.sp>prevSp[o]+5)sfxSpecial(EMP[p.e].id);prevSp[o]=p.sp})}
function setMute(m){muted=m;try{localStorage.setItem('saltanat-ses',m?'0':'1')}catch(e){}if(master)master.gain.value=m?0:.7;$('sndBtn').innerHTML=m?'Ses<br>kapalı':'Ses<br>açık';$('sndBtn').classList.toggle('off',m)}

// ---------- giriş ----------
let aimPt={x:800,y:450};
function hit(list,p){const tol=Math.max(14,24/(s0*cam.z));let best=null,bd=1e9;for(const r of list){if(r.dead)continue;const d=Math.hypot(r.x-p.x,r.y-p.y)-rad(r);if(d<tol&&d<bd){bd=d;best=r}}return best}
let multi=false;const pts=new Map();let gest=null;
const cssPt=e=>{const B=cv.getBoundingClientRect();return{x:e.clientX-B.left,y:e.clientY-B.top}};
function tap(p,e){const add=multi||e.shiftKey||e.ctrlKey;
 if(phase==='deploy'){if(!hit(D.regs,p))sel=new Set();return}
 if(phase!=='battle'||!S||S.over>=0)return;
 if(aim){aim=false;$('hint').textContent='';send({c:'sp',x:Math.round(p.x),y:Math.round(p.y)});return}
 const r=hit(S.r,p);
 if(r&&r.o===me&&!r.st){if(add){sel.has(r.id)?sel.delete(r.id):sel.add(r.id)}else sel=new Set([r.id]);return}
 if(r&&r.o!==me&&sel.size){send({c:'at',ids:[...sel],tid:r.id});SFX.drum(0,.6);SFX.drum(.15,.5);for(const id of sel)marks.delete(id);return}
 if(sel.size){const ids=[...sel];send({c:'mv',ids,x:Math.round(p.x),y:Math.round(p.y)});SFX.click();
  const own=ids.map(i=>S.r.find(r=>r.id===i)).filter(Boolean);if(own.length){const cx=own.reduce((s,r)=>s+r.x,0)/own.length,cy=own.reduce((s,r)=>s+r.y,0)/own.length;for(const r of own)marks.set(r.id,[p.x+(r.x-cx),p.y+(r.y-cy)])}}}
cv.addEventListener('pointerdown',e=>{try{cv.setPointerCapture(e.pointerId)}catch(_){}pts.set(e.pointerId,cssPt(e));
 if(pts.size===2){const [A,B]=[...pts.values()],m={x:(A.x+B.x)/2,y:(A.y+B.y)/2},s=s0*cam.z;if(D)D.drag=null;gest={mode:'pinch',d0:Math.hypot(A.x-B.x,A.y-B.y)||1,z0:cam.z,vx:m.x/s+cam.x,vy:m.y/s+cam.y};return}
 if(pts.size>2)return;const p=worldPt(e),c=cssPt(e);
 if(phase==='deploy'&&e.button!==2){const u=hit(D.regs,p);if(u){if(!(multi||e.shiftKey))sel=new Set();sel.add(u.id);D.drag={id:u.id,ox:u.x-p.x,oy:u.y-p.y};gest={mode:'drag'};return}}
 if((lineMode||e.button===2)&&(phase==='deploy'||phase==='battle')){gest={mode:'line',A:p,B:p};return}
 gest={mode:'tap',sx:c.x,sy:c.y,cx:cam.x,cy:cam.y}});
cv.addEventListener('pointermove',e=>{if(pts.has(e.pointerId))pts.set(e.pointerId,cssPt(e));aimPt=worldPt(e);if(!gest)return;
 if(gest.mode==='pinch'&&pts.size>=2){const [A,B]=[...pts.values()],m={x:(A.x+B.x)/2,y:(A.y+B.y)/2};cam.z=Math.max(1,Math.min(5,gest.z0*Math.hypot(A.x-B.x,A.y-B.y)/gest.d0));const s=s0*cam.z;cam.x=gest.vx-m.x/s;cam.y=gest.vy-m.y/s;clampCam();return}
 if(gest.mode==='line'){gest.B=worldPt(e);return}
 if(gest.mode==='drag'&&D&&D.drag){const p=worldPt(e),u=D.regs.find(r=>r.id===D.drag.id);u.x=p.x+D.drag.ox;u.y=p.y+D.drag.oy;clampZone(u,me);return}
 const c=cssPt(e);if(gest.mode==='tap'&&Math.hypot(c.x-gest.sx,c.y-gest.sy)>9)gest.mode='pan';
 if(gest.mode==='pan'){const s=s0*cam.z;cam.x=gest.cx-(c.x-gest.sx)/s;cam.y=gest.cy-(c.y-gest.sy)/s;clampCam()}});
function pUp(e){const had=pts.delete(e.pointerId);if(!had)return;
 if(gest&&gest.mode==='line'){const A=gest.A,B=worldPt(e);gest=null;if(Math.hypot(B.x-A.x,B.y-A.y)>30)applyLine(A,B);else tap(B,e);return}if(gest&&gest.mode==='tap'&&pts.size===0)tap(worldPt(e),e);
 if(gest&&gest.mode==='pinch'){if(pts.size<2)gest={mode:'none'}}if(pts.size===0){gest=null;if(D)D.drag=null}}
cv.addEventListener('pointerup',pUp);cv.addEventListener('pointercancel',pUp);
cv.addEventListener('wheel',e=>{e.preventDefault();const c=cssPt(e);zoomAt(e.deltaY<0?1.15:1/1.15,c.x,c.y)},{passive:false});
$('zIn').onclick=()=>zoomAt(1.3,cw/2,ch/2);$('zOut').onclick=()=>zoomAt(1/1.3,cw/2,ch/2);$('zAll').onclick=()=>{cam.z=1;clampCam()};
$('bMulti').onclick=()=>{multi=!multi;$('bMulti').classList.toggle('on',multi)};
let lineMode=false;document.querySelectorAll('.lnb').forEach(b=>b.onclick=()=>{lineMode=!lineMode;document.querySelectorAll('.lnb').forEach(x=>x.classList.toggle('on',lineMode));$('hint').textContent=lineMode?'Haritada parmağınla bir çizgi çiz: seçili birlikler o çizgide sıralanır. Seçili birlik yoksa hepsi dizilir.':'';$('hint').style.opacity=lineMode?1:0});
cv.addEventListener('contextmenu',e=>e.preventDefault());
function lineTargets(){if(phase==='deploy')return D.regs.filter(u=>!sel.size||sel.has(u.id));const L=S.r.filter(r=>r.o===me&&!r.st&&sel.has(r.id));return L.length?L:S.r.filter(r=>r.o===me&&!r.st&&r.ty!==4)}
function applyLine(A,B){const list=lineTargets();if(!list.length)return;
 if(phase==='deploy'){for(const q of lineSlots(list,A,B,me)){const u=q.r;u.x=q.x;u.y=q.y;if(u.ty!==3&&u.ty!==4)u.f=q.f;u.a=q.a;clampZone(u,me)}return}
 if(phase!=='battle'||S.over>=0)return;const ids=list.map(r=>r.id);if(!sel.size)sel=new Set(ids);
 SFX.click();send({c:'ln',ids,ax:Math.round(A.x),ay:Math.round(A.y),bx:Math.round(B.x),by:Math.round(B.y)});for(const q of lineSlots(list,A,B,me))marks.set(q.r.id,[q.x,q.y])}
function fullscreen(){const d=document,el=d.documentElement;if(d.fullscreenElement||d.webkitFullscreenElement){(d.exitFullscreen||d.webkitExitFullscreen).call(d);return}
 const rq=el.requestFullscreen||el.webkitRequestFullscreen;if(!rq){$('hint').textContent='Bu tarayıcı tam ekranı desteklemiyor. iPhone’da Paylaş > Ana Ekrana Ekle ile tam ekran açılır.';return}
 Promise.resolve(rq.call(el)).then(()=>screen.orientation&&screen.orientation.lock&&screen.orientation.lock('landscape').catch(()=>{})).catch(()=>{})}
$('fsBtn').onclick=fullscreen;$('sndBtn').onclick=()=>{au();setMute(!muted)};setMute(muted);$('bFs').onclick=fullscreen;
$('rotOk').onclick=()=>$('game').classList.add('portraitOk');
addEventListener('resize',()=>setTimeout(fit,100));
const GN=['Hepsi','Piyade','Menzilli','Süvari','Top','Komutan'],GK=['Q','1','2','3','4','5'];
function buildGroups(){$('groups').innerHTML=GN.map((n,i)=>`<button class="cb" data-g="${i}"><span class="n">${n}</span><span class="k" data-c="${i}">${GK[i]}</span></button>`).join('');
 $('groups').querySelectorAll('[data-g]').forEach(b=>b.onclick=()=>selGroup(+b.dataset.g))}
function selGroup(g){sel=new Set(S.r.filter(r=>r.o===me&&!r.st&&(g===0?r.ty!==4:r.ty===g-1)).map(r=>r.id));syncGroups()}
function syncGroups(){}
document.querySelectorAll('[data-o]').forEach(b=>b.onclick=()=>order(b.dataset.o));
function order(o){if(!sel.size)return;const ids=[...sel];if(o==='ch'){SFX.horn([[294,.2,0],[392,.5,.2]],.13);SFX.gallop(4)}else SFX.click();if(o==='ch')send({c:'ch',ids});else if(o==='st')send({c:'st',ids});else send({c:'fm',ids,f:o==='f1'?1:0});if(o==='ch'||o==='st')for(const id of ids)marks.delete(id)}
$('bSp').onclick=()=>spPress();
function spPress(){const p=S.p[me];if(p.sp>0)return;if(EMP[p.e].id==='mem'){aim=!aim;$('hint').textContent=aim?'Ok yağdırmak istediğin yere dokun.':'';$('hint').style.opacity=aim?1:0;}else send({c:'sp'})}
addEventListener('keydown',e=>{if(e.target.tagName==='INPUT'||!$('game').classList.contains('on'))return;const k=e.key.toLowerCase();
 if(phase==='deploy'){if(k==='h')document.querySelector('[data-df="0"]').click();else if(k==='b')document.querySelector('[data-df="1"]').click();else if(k==='enter')$('bReady').click();return}
 if(phase!=='battle')return;
 if(k==='q')selGroup(0);else if(k>='1'&&k<='5')selGroup(+k);else if(k==='f')order('ch');else if(k==='g')order('st');else if(k==='h')order('f0');else if(k==='b')order('f1');else if(k===' '){e.preventDefault();spPress()}else if(k==='escape'){sel=new Set();aim=false}});
let hudT=0;function hud(){sfxTick();if(phase==='battle'){const sum=o=>S.r.filter(r=>r.o===o&&!r.st).reduce((s,r)=>s+r.hp,0);
  $('hpMe').firstChild.style.width=Math.min(100,100*sum(me)/(S.tot[me]||1))+'%';$('hpFoe').firstChild.style.width=Math.min(100,100*sum(1-me)/(S.tot[1-me]||1))+'%';
  const n=[0,1,2,3,4,5].map(g=>S.r.filter(r=>r.o===me&&!r.st&&(g===0?r.ty!==4:r.ty===g-1)).length);
  document.querySelectorAll('#groups [data-g]').forEach(b=>{const g=+b.dataset.g;b.querySelector('.k').textContent=GK[g]+' · '+n[g];b.classList.toggle('no',!n[g]);
   const ids=S.r.filter(r=>r.o===me&&!r.st&&(g===0?r.ty!==4:r.ty===g-1)).map(r=>r.id);b.classList.toggle('on',ids.length>0&&ids.every(i=>sel.has(i))&&(g===0||sel.size===ids.length))});
  const p=S.p[me],E=EMP[p.e];$('spR').textContent=p.sp>0?Math.ceil(p.sp)+' sn':aim?'Hedef seç':'Hazır! (Boşluk)';$('spCd').style.height=100*Math.min(1,p.sp/E.cd)+'%';$('bSp').classList.toggle('no',p.sp>0);
  const one=sel.size===1&&S.r.find(r=>sel.has(r.id));$('mid').textContent=one&&one.ty===4?cmdOf(me).ad:sel.size?sel.size+' birlik seçili':'Birlik seç';
  [0,1].forEach(o=>{if(S.p[o].cl&&!S.p[o].clShown){S.p[o].clShown=1;SFX.horn([[196,.6,0],[147,1.4,.6]],.2);banner(cmdOf(o).ad+' düştü!',3000,o===me?'ORDUN SARSILDI':'DÜŞMAN SARSILDI')}})}
 else{$('hpMe').firstChild.style.width='100%';$('hpFoe').firstChild.style.width='100%'}}
function banner(txt,ms=2600,sub=''){const b=$('banner');b.innerHTML='';if(sub){const sm=document.createElement('small');sm.textContent=sub;b.append(sm)}b.append(txt);b.classList.add('on');clearTimeout(banner.t);banner.t=setTimeout(()=>b.classList.remove('on'),ms)}
function showEnd(w){running=false;phase='end';const win=w===me;ambSet(0);if(w!==-2)sfxEnd(win);
 $('endT').textContent=w===-2?'Bağlantı koptu':win?'Zafer!':'Yenilgi';
 $('endS').textContent=w===-2?'Rakibinle bağlantı kesildi.':win?EMP[S.p[me].e].ad+' kazandı. Düşman ordusu bozguna uğradı!':EMP[S.p[1-me].e].ad+' ordunu bozguna uğrattı.';
 $('endF').textContent='Biliyor muydun? '+(w===-2?EMP[myEmp].bil:cmdOf(w).bil);show('end');if(w===-2){$('bAgain').disabled=true;$('bAgain').textContent='Rakip yok'}}
let last=0;
function loop(now){if(!running)return;const dt=Math.min(.05,(now-last)/1000);last=now;const t=now/1000;
 if(phase==='battle'){if(mode!=='guest'){let r=dt;while(r>0){const s=Math.min(r,1/60);step(s);if(mode==='ai')aiStep(s);r-=s}
   if(mode==='host'&&conn&&conn.open){sendAcc+=dt;if(sendAcc>.05){sendAcc=0;conn.send(snap())}}}
  else{const k=Math.min(1,dt*10);for(const r of S.r){if(r.nx==null)continue;r.x+=(r.nx-r.x)*k;r.y+=(r.ny-r.y)*k;r.a+=angTo(r.a,r.na)*k}for(const q of S.pr)q.t+=dt}
  for(const id of [...sel])if(!S.r.some(r=>r.id===id&&!r.st))sel.delete(id)}
 draw(t,dt);hudT-=dt;if(hudT<=0){hudT=.1;hud()}
 if(phase==='battle'&&S.over>=0){if(mode==='host'&&conn&&conn.open)conn.send(snap());const w=S.over;running=false;setTimeout(()=>showEnd(w),1200);return}
 requestAnimationFrame(loop)}
}
</script>
</body>
</html>
