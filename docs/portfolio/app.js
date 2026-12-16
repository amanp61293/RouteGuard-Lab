"use strict";
const D=window.ROUTEGUARD_DATA;
const $=id=>document.getElementById(id);
const fmt=n=>n.toLocaleString("en-US");
const labels={legitimate:"Legitimate",invalid:"Invalid origin",failed:"Failed",unreachable:"Unreachable",other:"Other origin"};
const colors={legitimate:"#53e0b3",invalid:"#fb8385",failed:"#8693a2",unreachable:"#8693a2",other:"#e7b877"};
const configs={
 resilience:{title:"What happens when a provider fails?",description:"A customer has two upstream connections. Remove one or both providers to see how redundancy protects its route to the destination.",label:"Network disruption",options:["Normal operation","Provider AS2 fails","Both providers fail","Link AS2–AS4 fails"],kicker:"OUTAGE EXPERIMENT"},
 security:{title:"Can networks reject invalid routes?",description:"Compare how many networks select an authorized route as route origin validation (ROV) is adopted. This uses six synthetic ASes and a fixed random seed.",label:"Target ROV adoption",options:["0%","25%","50%","75%","100%"],kicker:"SECURITY EXPERIMENT"},
 decision:{title:"Why was this route selected?",description:"AS4 receives two equally long provider routes to AS1. Follow the engine’s recorded decisions to see how its tie-break selects the winning path.",label:"Recorded decision",options:D.decisions.map(d=>"Via AS"+d.sender+" · "+(d.accepted?"Accepted":"Rejected")),kicker:"ROUTE INSPECTION"}
};
let lab="resilience",scenario=0,selected=4;
const layouts={resilience:{nodes:{1:[.5,.12],2:[.25,.43],3:[.75,.43],4:[.5,.8]},edges:[[1,2],[1,3],[2,4],[3,4]]},security:{nodes:{1:[.5,.13],2:[.27,.43],3:[.75,.43],4:[.13,.8],5:[.58,.8],6:[.88,.8]},edges:[[1,2],[1,3],[2,4],[3,5],[3,6]]}};
function draw(canvas,kind,nodes,focus,broken=[],candidate=null,hero=false){
 const rect=canvas.getBoundingClientRect();if(rect.width===0)return;
 const ratio=Math.min(window.devicePixelRatio||1,2),w=rect.width,h=rect.height;
 canvas.width=Math.round(w*ratio);canvas.height=Math.round(h*ratio);
 const ctx=canvas.getContext("2d");ctx.scale(ratio,ratio);
 const model=layouts[kind],pad=Math.min(38,w*.09),vpad=15;
 const pos={};for(const [id,p] of Object.entries(model.nodes))pos[id]=[pad+p[0]*(w-2*pad),vpad+p[1]*(h-2*vpad)];
 const map=new Map(nodes.map(n=>[n.asn,n]));
 const pth=candidate||map.get(focus)?.path||[];
 const active=(a,b)=>pth.some((x,i)=>i>0&&((x===a&&pth[i-1]===b)||(x===b&&pth[i-1]===a)));
 ctx.fillStyle="#30404e";for(let x=8;x<w;x+=22)for(let y=8;y<h;y+=22){ctx.globalAlpha=.45;ctx.fillRect(x,y,1,1)}ctx.globalAlpha=1;
 const r=hero?19:Math.min(23,w*.064);
 for(const [a,b] of model.edges){const [x,y]=pos[a],[xx,yy]=pos[b],angle=Math.atan2(yy-y,xx-x);
  const failed=map.get(a).state==="failed"||map.get(b).state==="failed"||broken.some(e=>e[0]===a&&e[1]===b);
  ctx.strokeStyle=failed?"#788491":active(a,b)?"#81aefa":"#506576";ctx.lineWidth=active(a,b)&&!failed?3:1.5;ctx.setLineDash(failed?[6,5]:[]);
  const ex=xx-Math.cos(angle)*(r+4),ey=yy-Math.sin(angle)*(r+4);
  ctx.beginPath();ctx.moveTo(x+Math.cos(angle)*r,y+Math.sin(angle)*r);ctx.lineTo(ex,ey);ctx.stroke();ctx.setLineDash([]);
  ctx.fillStyle=ctx.strokeStyle;ctx.beginPath();ctx.moveTo(ex,ey);ctx.lineTo(ex-8*Math.cos(angle-.45),ey-8*Math.sin(angle-.45));ctx.lineTo(ex-8*Math.cos(angle+.45),ey-8*Math.sin(angle+.45));ctx.closePath();ctx.fill();
 }
 for(const n of nodes){const [x,y]=pos[n.asn];const c=colors[n.state]||colors.other;
  if(n.asn===focus){ctx.beginPath();ctx.arc(x,y,r+5,0,Math.PI*2);ctx.strokeStyle="#81aefa";ctx.lineWidth=2;ctx.stroke()}
  ctx.beginPath();ctx.arc(x,y,r,0,Math.PI*2);ctx.fillStyle="#1c2c38";ctx.fill();ctx.strokeStyle=c;ctx.lineWidth=2;ctx.stroke();
  ctx.fillStyle="#eef3f8";ctx.textAlign="center";ctx.textBaseline="middle";ctx.font="600 "+(hero?11:12)+"px system-ui";ctx.fillText("AS"+n.asn,x,y);
  if(!hero){ctx.fillStyle=c;ctx.font="10px system-ui";ctx.textBaseline="top";ctx.fillText(n.state==="failed"?"Failed":n.state==="unreachable"?"No route":n.rov?"ROV enabled":kind==="resilience"&&n.asn===1?"Origin":"",x,y+r+8)}
 }
}
function options(el,list){el.replaceChildren(...list.map((label,i)=>{const o=document.createElement("option");o.value=i;o.textContent=label;return o}))}
function metrics(items){$("outcomeMetrics").replaceChildren(...items.map(([label,value])=>{let div=document.createElement("div"),b=document.createElement("strong"),s=document.createElement("small");b.textContent=value;s.textContent=label;div.append(b,s);return div}))}
function table(headers,rows){$("tableHead").replaceChildren();const tr=document.createElement("tr");for(const h of headers){const th=document.createElement("th");th.textContent=h;tr.append(th)}$("tableHead").append(tr);
 $("tableBody").replaceChildren(...rows.map(row=>{const tr=document.createElement("tr");row.forEach((v,i)=>{const td=document.createElement("td");td.textContent=v.text??v;if(v.state)td.className="state-"+v.state;tr.append(td)});return tr}))}
function data(){return lab==="security"?D.security[scenario]:lab==="resilience"?D.resilience[scenario]:D.resilience[0]}
function render(){
 const current=data();const n=current.nodes.find(x=>x.asn===selected)||current.nodes[0];
 $("inspect").value=String(current.nodes.indexOf(n));
 $("detail").replaceChildren();const b=document.createElement("b");b.textContent="AS"+n.asn+" · "+labels[n.state];$("detail").append(b,document.createTextNode(n.path.length?n.path.map(x=>"AS"+x).join(" → "):"No selected route"));
 if(lab==="security"){
   $("outcomeTitle").textContent=current.legitimate+" of 6 select a legitimate route";
   $("outcomeText").textContent="At "+current.percent+"% target adoption, "+current.adopters+" of 6 networks enable ROV. The invalid originating network retains its own route even at full adoption.";
   metrics([["Legitimate",current.legitimate],["Invalid origin",current.invalid],["ROV adopters",current.adopters],["Unreachable",current.unreachable]]);
 }else if(lab==="resilience"){
   $("outcomeTitle").textContent=current.score+"% legitimate route retention";
   $("outcomeText").textContent=["All four networks have a legitimate route to AS1.","AS2 fails, but AS4 retains its route through AS3.","Both providers fail, leaving AS4 isolated from the origin.","The AS2–AS4 link fails, but AS4 switches to AS3."][scenario];
   metrics([["Retained routes",current.retained+"/4"],["Lost connectivity",current.lost],["Changed paths",current.changed],["Failed networks",current.failed]]);
 }else{
   const d=D.decisions[scenario];$("outcomeTitle").textContent=d.accepted?"Candidate accepted":"Candidate rejected";
   $("outcomeText").textContent=d.reason+". The final selected route is AS4 → AS2 → AS1. An accepted candidate is not necessarily the final winner.";
   metrics([["Candidate sender","AS"+d.sender],["Candidate hops",d.path.length],["Final next hop","AS2"],["Final route","2 hops"]]);
 }
 $("tableTitle").textContent=lab==="decision"?"Decision log":"Selected routes";
 $("tableNote").textContent=lab==="decision"?"Chronological candidate events":"Destination 192.0.2.1";
 if(lab==="decision")table(["Via","Result","Reason","Candidate path"],D.decisions.map(d=>["AS"+d.sender,d.accepted?"Accepted":"Rejected",d.reason,[4,...d.path].map(x=>"AS"+x).join(" → ")]));
 else table(["Network","Route status",...(lab==="security"?["ROV"]:[]),"Selected path"],current.nodes.map(n=>["AS"+n.asn,{text:labels[n.state],state:n.state},...(lab==="security"?[n.rov?"Enabled":"Off"]:[]),n.path.length?n.path.map(x=>"AS"+x).join(" → "):"—"]));
 draw($("network"),lab==="security"?"security":"resilience",current.nodes,n.asn,lab==="resilience"&&scenario===3?[[2,4]]:[],lab==="decision"?[4,...D.decisions[scenario].path]:null);
}
function setup(newLab){
 lab=newLab;scenario=0;selected=lab==="security"?1:4;
 for(const b of document.querySelectorAll("[data-lab]"))b.setAttribute("aria-pressed",String(b.dataset.lab===lab));
 const c=configs[lab];$("labTitle").textContent=c.title;$("labDescription").textContent=c.description;$("labKicker").textContent=c.kicker;$("scenarioLabel").textContent=c.label;
 options($("scenario"),c.options);options($("inspect"),data().nodes.map(n=>"AS"+n.asn));render();
}
document.querySelectorAll("[data-lab]").forEach(b=>b.addEventListener("click",()=>setup(b.dataset.lab)));
$("scenario").addEventListener("change",e=>{scenario=Number(e.target.value);render()});
$("inspect").addEventListener("change",e=>{selected=data().nodes[Number(e.target.value)].asn;render()});
$("reset").addEventListener("click",()=>setup(lab));
options($("benchSelect"),D.benchmarks.map(b=>b.name));$("benchSelect").value="2";
function bench(){const b=D.benchmarks[Number($("benchSelect").value)],max=Math.max(...b.times);
 $("bars").replaceChildren(...b.times.map((t,i)=>{const row=document.createElement("div");row.className="bar-row";const label=document.createElement("span"),track=document.createElement("div"),bar=document.createElement("div"),value=document.createElement("b");label.textContent="Phase "+(i+1);track.className="track";bar.className="bar";bar.style.width=100*t/max+"%";bar.style.background=["#768697","#81aefa","#53e0b3"][i];value.textContent=t.toFixed(3)+"s";track.append(bar);row.append(label,track,value);return row}));
 $("benchSummary").replaceChildren(...[[((1-b.times[2]/b.times[0])*100).toFixed(1)+"%","observed reduction"],[(b.times[0]/b.times[2]).toFixed(2)+"×","observed speedup"],[fmt(b.rows),"matching rows"]].map(([value,label])=>{const d=document.createElement("div"),s=document.createElement("strong");s.textContent=value;d.append(s,document.createTextNode(label));return d}))
}
$("benchSelect").addEventListener("change",bench);
function resize(){draw($("heroGraph"),"resilience",D.resilience[0].nodes,4,[],null,true);render()}
window.addEventListener("resize",resize);
setup("resilience");bench();resize();
