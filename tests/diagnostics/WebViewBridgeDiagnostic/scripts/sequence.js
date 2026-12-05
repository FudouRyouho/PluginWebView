// Cycles through result shapes, one per Update() call (about one per second), and repeats.
// The result of call N is observed by the plugin asynchronously, so a poll at tick N sees the value returned by call N-1 or N.
var i = 0;
var cases = [
  function(){ return 'hello'; },
  function(){ return 42; },
  function(){ return ''; },
  function(){ return null; },
  function(){ return undefined; },
  function(){ return {a:1,b:[2,3]}; },
  function(){ return 'line1\nline2 \u00f1 "q" \\ end'; },
  function(){ return '3.5'; },
  function(){ return true; },
  function(){ return [1,2]; },
  function(){ throw new Error('diag throw'); },
  function(){ var t=Date.now(); while(Date.now()-t<1500){} return 'slow done'; },
  function(){ return new Array(5001).join('x'); },
  function(){ return '\ud83d\ude00 emoji'; }
];
function Update(){
  var k = i++ % (cases.length + 1);        // loops forever, so polling can start at any time
  if (k === cases.length) return 'cycle-end';
  return cases[k]();
}
