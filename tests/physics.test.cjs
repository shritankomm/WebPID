// Run from a clone: node tests/physics.test.cjs
// Optional argument: path to an alternative WebPID HTML file.
// Executes the actual DOM-independent physics function; not a browser or hardware test.
const fs=require('node:fs'),vm=require('node:vm'),assert=require('node:assert/strict'),path=require('node:path');
const html=fs.readFileSync(process.argv[2] || path.join(__dirname,'..','index.html'),'utf8');
const code=html.split('<script>')[1].split('</script>')[0];
assert(code.includes('let s=fresh()'), 'Physics/UI boundary changed: update this harness');
const prefix=code.split('let s=fresh()')[0];
vm.runInNewContext(prefix+`
const tuned={kp:40,ki:4,kd:5}, base={speedLoop:true,speed:0,noise:false};
function simulate(mode,g=tuned){let s=fresh();if(mode==='wind')s.bias=true;if(mode==='shift')s.shift=true;if(mode==='weave')s.weave=true;if(mode==='auto'){s.auto=true;s.nextAuto=2;}let moments=[];for(let j=0;j<2400&&!s.fallen;j++){if(mode==='gust'&&j===400)kick(s,1);step(s,profiles.small,g,base);if(j%200===0)moments.push({t:s.t,a:s.a,ref:s.ref,u:s.u,i:s.ii,d:s.d,p:s.p,push:s.push})}return {s,moments}}
const free=simulate('none'),gust=simulate('gust'),wind=simulate('wind'),shift=simulate('shift'),weave=simulate('weave'),auto=simulate('auto'),zero=simulate('none',{kp:0,ki:0,kd:0});
for (let [name,trial] of Object.entries({free,gust,wind,shift,weave,auto,zero})){console.log(name, {fallen:trial.s.fallen,peak:trial.s.peak,ref:trial.s.ref,recovery:trial.s.recoveredAt,integral:trial.s.ii});if(name!=='zero')assert(!trial.s.fallen,name);}
assert(zero.s.fallen);assert(gust.s.peak>free.s.peak);assert(wind.moments.some(p=>Math.abs(p.i)>.001));assert(shift.moments.some(p=>Math.abs(p.ref)>.03));assert(weave.moments.some(p=>p.ref>0)&&weave.moments.some(p=>p.ref<0));assert(auto.s.push!==0);assert(gust.moments.some(p=>Math.abs(p.d)>.001));assert(auto.s.peak===simulate('auto').s.peak);
assert(gust.s.peak>5.5 && gust.s.peak<7.0, 'baseline peak');
assert(gust.s.recoveredAt>2 && gust.s.recoveredAt<3.5, 'baseline recovery');
assert(gust.moments.some(p=>Math.abs(p.p)>.001), 'P is active');
for(const name of ['small','large']) for(const sign of [-1,1]){
 let state=fresh(); const plant=profiles[name];
 for(let j=0;j<12000&&!state.fallen;j++){ if(j===400)kick(state,sign); step(state,plant,tuned,{speedLoop:true,speed:.25,noise:false});assert(Math.abs(state.u)<=plant.max+1e-10); }
 assert(!state.fallen, name+' signed 60s disturbance'); assert(Math.abs(state.v-.25)<.02, name+' speed');
 console.log(name,sign,'60-second run', {peak:state.peak,velocity:state.v});
}
console.log('WebPID numeric regression checks passed.');
`,{console,assert});
