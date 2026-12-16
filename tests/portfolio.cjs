// Dependency-free UI logic smoke test. Stub DOM/canvas, not a real browser test.
const fs=require('node:fs'),vm=require('node:vm'),assert=require('node:assert/strict'),path=require('node:path');
class El {
 constructor(){this.children=[];this.style={};this.events={};this.value='';this.dataset={};this.textContent='';}
 append(...nodes){this.children.push(...nodes)}
 replaceChildren(...nodes){this.children=nodes}
 addEventListener(name,fn){this.events[name]=fn}
 setAttribute(name,value){this[name]=value}
 getBoundingClientRect(){return {width:600,height:320}}
 getContext(){return new Proxy({}, {get:(t,p)=>t[p]??(()=>{}),set:(t,p,v)=>(t[p]=v,true)})}
}
const ids=new Map(),$=id=>{if(!ids.has(id))ids.set(id,new El());return ids.get(id)};
const buttons=['resilience','security','decision'].map(l=>{const b=new El();b.dataset.lab=l;return b});
const window={devicePixelRatio:1,addEventListener(){}};
const document={getElementById:$,querySelectorAll:()=>buttons,createElement:()=>new El(),createTextNode:s=>s};
const context=vm.createContext({window,document,console});
const root=path.join(__dirname,'../docs/portfolio');
for(const file of ['results.js','app.js'])vm.runInContext(fs.readFileSync(path.join(root,file),'utf8'),context);
const change=(id,value)=>{$(id).value=String(value);$(id).events.change({target:$(id)})};
assert.equal($('outcomeTitle').textContent,'100% legitimate route retention');
change('scenario',1);assert.equal($('outcomeTitle').textContent,'75% legitimate route retention');assert.equal($('detail').children[1],'AS4 → AS3 → AS1');
change('scenario',2);assert.equal($('detail').children[1],'No selected route');
change('scenario',3);assert.equal($('outcomeTitle').textContent,'100% legitimate route retention');
buttons[1].events.click();assert.match($('outcomeTitle').textContent,/0 of 6/);
change('scenario',4);assert.match($('outcomeTitle').textContent,/5 of 6/);
change('inspect',4);assert.match($('detail').children[0].textContent,/Invalid origin/);
buttons[2].events.click();change('scenario',1);assert.equal($('outcomeTitle').textContent,'Candidate rejected');
$('reset').events.click();assert.equal($('outcomeTitle').textContent,'Candidate accepted');
change('benchSelect',0);assert.equal($('benchSummary').children[0].children[0].textContent,'55.9%');
console.log('Portfolio interaction checks passed (mock DOM).');
