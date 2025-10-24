const url = "ws://localhost:12345";
const info = document.getElementById("info");
const c = document.getElementById("c");
const ctx = c.getContext("2d");

let agents = [];
let goals = [];
let tick = 0;

function draw(){
  ctx.clearRect(0,0,c.width,c.height);
  const W = c.width, H = c.height;
  // draw grid
  const cols = 40, rows = 25;
  const cellW = W/cols, cellH = H/rows;
  ctx.globalAlpha = 0.2;
  for (let i=0;i<=cols;i++){ ctx.beginPath(); ctx.moveTo(i*cellW,0); ctx.lineTo(i*cellW,H); ctx.stroke(); }
  for (let j=0;j<=rows;j++){ ctx.beginPath(); ctx.moveTo(0,j*cellH); ctx.lineTo(W,j*cellH); ctx.stroke(); }
  ctx.globalAlpha = 1.0;
  // goals
  goals.forEach(g => {
    ctx.beginPath();
    ctx.rect(g.x*cellW, g.y*cellH, cellW, cellH);
    ctx.stroke();
  });
  // agents
  agents.forEach(a => {
    ctx.beginPath();
    ctx.arc((a.x+0.5)*cellW, (a.y+0.5)*cellH, Math.min(cellW,cellH)*0.3, 0, Math.PI*2);
    ctx.fill();
  });
  info.textContent = `Tick ${tick} | Agents: ${agents.length}`;
  requestAnimationFrame(draw);
}

const ws = new WebSocket(url);
ws.onopen = () => { info.textContent = "Connected"; };
ws.onmessage = (ev) => {
  try {
    const msg = JSON.parse(ev.data);
    if (msg.type === "state"){
      agents = msg.agents;
      goals = msg.goals || [];
      tick = msg.tick;
    }
  } catch {}
};
ws.onclose = () => { info.textContent = "Disconnected"; };

draw();
