// 2D ink character standing in a 3D set. It is redrawn every frame on a plane facing +z.
import * as THREE from 'three';
import { makeCanvas, colorMap } from 'flip/common.js';

const CW = 1000, CH = 1300; // drawing size; the feet stand at (500, 1260)
export function inkPerson({ shirt = '#f2c230', ink = '#0d0b10', hair = '#a5562a', hat = null, height = 3.2 }) {
  const c = makeCanvas(CW, CH, () => { }), g = c.getContext('2d'), t = colorMap(c);
  const m = new THREE.Mesh(new THREE.PlaneGeometry(height * CW / CH, height), new THREE.MeshBasicMaterial({ map: t, transparent: true, alphaTest: .02 }));
  m.geometry.translate(0, height * (.5 - 40 / CH), 0); m.castShadow = true; m.customDepthMaterial = new THREE.MeshDepthMaterial({ depthPacking: THREE.RGBADepthPacking, map: t, alphaTest: .5 });
  // light: brightness of the drawing inside the scene (makes up for the film curve)
  // pose({ handL, handR: [x, y], elbowL, elbowR, footL, footR, look: -1..1, tilt, bounce, snore: seconds,
  //   sweat, eyes: normal|firm|tired|asleep|panic, mouth: smile|flat|scream|teeth|small })
  m.userData.light = (b, color = '#fff') => { m.material.color.set(color).multiplyScalar(b); };
  m.userData.pose = ({ handL = [290, 860], handR = [710, 860], elbowL = 30, elbowR = 30, footL = [420, 1255], footR = [580, 1255], eyes = 'normal', mouth = 'smile', look = 0, tilt = 0, bounce = 0, snore = -1, sweat = false } = {}) => {
    g.clearRect(0, 0, CW, CH); g.lineCap = g.lineJoin = 'round'; g.save(); g.translate(0, bounce);
    const line = (p, w = 17) => { g.strokeStyle = ink; g.lineWidth = w; g.beginPath(); g.moveTo(...p[0]); p.length === 3 ? g.quadraticCurveTo(...p[1], ...p[2]) : g.lineTo(...p[1]); g.stroke(); };
    for (const [x, p] of [[450, footL], [550, footR]]) { line([[x, 960], [(x + p[0]) / 2 + (p[0] < 500 ? -12 : 12), 1100], [p[0], p[1] - bounce]]); line([[p[0], p[1] - bounce], [p[0] + (p[0] < 500 ? -34 : 34), p[1] - bounce + 3]], 20); }
    const coat = new Path2D('M425 600C350 700 338 900 372 985Q500 1025 628 985C662 900 650 700 575 600Z'); g.fillStyle = shirt; g.fill(coat);
    g.save(); g.clip(coat); g.fillStyle = 'rgba(0,0,0,.17)'; g.beginPath(); g.ellipse(650, 830, 95, 260, .1, 0, 7); g.fill(); g.restore(); g.strokeStyle = ink; g.lineWidth = 17; g.stroke(coat);
    line([[500, 690], [500, 990]], 8); for (const y of [745, 825, 905]) { g.fillStyle = ink; g.beginPath(); g.arc(524, y, 10, 0, 7); g.fill(); }
    const arm = (a, b, elbow, s) => { line([a, [(a[0] + b[0]) / 2 + s * elbow, (a[1] + b[1]) / 2 + elbow * .5], b]); g.fillStyle = '#fff'; g.beginPath(); g.arc(b[0], b[1], 21, 0, 7); g.fill(); g.lineWidth = 13; g.stroke(); };
    arm([405, 690], handL, elbowL, -1); arm([595, 690], handR, elbowR, 1);
    g.translate(500, 600); g.rotate(tilt); g.translate(-500, -600);
    g.fillStyle = '#fff'; g.strokeStyle = ink; g.lineWidth = 19; g.beginPath(); g.ellipse(500, 405, 205, 215, 0, 0, 7); g.fill(); g.save(); g.clip(); g.fillStyle = 'rgba(40,40,90,.13)'; g.beginPath(); g.ellipse(660, 480, 110, 230, .3, 0, 7); g.fill(); g.restore(); g.beginPath(); g.ellipse(500, 405, 205, 215, 0, 0, 7); g.stroke();
    if (hat === 'rain') { g.fillStyle = shirt; g.beginPath(); g.moveTo(240, 330); g.quadraticCurveTo(300, 290, 330, 285); g.bezierCurveTo(330, 110, 670, 110, 670, 285); g.quadraticCurveTo(705, 292, 765, 335); g.quadraticCurveTo(500, 262, 240, 330); g.closePath(); g.fill(); g.lineWidth = 17; g.stroke(); line([[332, 285], [500, 235], [668, 285]], 9); }
    else if (hat === 'captain') { g.fillStyle = '#f7f5ee'; g.beginPath(); g.moveTo(300, 285); g.bezierCurveTo(230, 130, 770, 130, 700, 285); g.closePath(); g.fill(); g.lineWidth = 17; g.stroke(); g.fillStyle = '#22305c'; g.beginPath(); g.roundRect(298, 250, 404, 58, 14); g.fill(); g.stroke(); g.fillStyle = '#15131a'; g.beginPath(); g.ellipse(500, 312, 215, 30, 0, 0, Math.PI); g.fill(); g.fillStyle = '#f2c230'; g.beginPath(); g.arc(500, 232, 32, 0, 7); g.fill(); g.lineWidth = 11; g.stroke(); }
    else { g.fillStyle = hair; g.beginPath(); g.moveTo(305, 330); for (const [x, y] of [[290, 220], [370, 245], [390, 140], [470, 205], [530, 120], [580, 205], [660, 160], [665, 250], [715, 250], [695, 335]]) g.lineTo(x, y); g.quadraticCurveTo(500, 245, 305, 330); g.closePath(); g.fill(); g.lineWidth = 15; g.stroke(); }
    const dx = look * 26;
    for (const s of [-1, 1]) {
      const x = 500 + s * 78 + dx, y = 415; g.fillStyle = ink; g.strokeStyle = ink;
      if (eyes === 'asleep') { g.lineWidth = 13; g.beginPath(); g.arc(x, y - 8, 34, .25, Math.PI - .25); g.stroke(); }
      else if (eyes === 'panic') { g.fillStyle = '#fff'; g.lineWidth = 12; g.beginPath(); g.arc(x, y, 50, 0, 7); g.fill(); g.stroke(); g.fillStyle = ink; g.beginPath(); g.arc(x + dx * .4, y, 13, 0, 7); g.fill(); line([[x - 36, 336 + s * 10], [x + 36, 336 - s * 10]], 12); }
      else { g.beginPath(); g.ellipse(x, y, 21, 29, 0, 0, 7); g.fill(); if (eyes === 'tired') { g.fillStyle = '#fff'; g.fillRect(x - 32, y - 36, 64, 33); line([[x - 32, y - 3], [x + 32, y - 3]], 11); } else line([[x - 30, 350 + (eyes === 'firm' ? s * -16 : 0)], [x + 30, 350 + (eyes === 'firm' ? s * 16 : 0)]], 11); }
    }
    g.strokeStyle = ink; g.lineWidth = 12; g.beginPath();
    if (mouth === 'smile') { g.arc(500 + dx, 480, 52, .25, Math.PI - .4); g.stroke(); } else if (mouth === 'flat') { g.moveTo(455 + dx, 528); g.lineTo(545 + dx, 522); g.stroke(); }
    else if (mouth === 'scream') { g.fillStyle = '#5d1220'; g.ellipse(500 + dx, 535, 42, 52, 0, 0, 7); g.fill(); g.stroke(); } else if (mouth === 'teeth') { g.fillStyle = '#fff'; g.roundRect(438 + dx, 500, 124, 50, 16); g.fill(); g.stroke(); g.lineWidth = 6; for (let i = 1; i < 5; i++) { g.beginPath(); g.moveTo(438 + dx + i * 25, 502); g.lineTo(438 + dx + i * 25, 548); g.stroke(); } }
    else { g.ellipse(500 + dx, 528, 17, 13, 0, 0, 7); g.fillStyle = '#5d1220'; g.fill(); g.stroke(); }
    if (sweat) { g.fillStyle = '#7cc9f2'; g.lineWidth = 8; for (const [x, y] of [[255, 330], [745, 300]]) { g.beginPath(); g.moveTo(x, y - 34); g.quadraticCurveTo(x + 26, y + 12, x, y + 22); g.quadraticCurveTo(x - 26, y + 12, x, y - 34); g.fill(); g.stroke(); } }
    g.restore();
    if (snore >= 0) for (let i = 0; i < 3; i++) { const q = (snore * .55 + i / 3) % 1; g.globalAlpha = Math.sin(q * Math.PI); g.font = `900 ${50 + q * 75}px "Arial Black"`; g.fillStyle = '#fff'; g.strokeStyle = ink; g.lineWidth = 13; const x = 690 + q * 170 + Math.sin(q * 7) * 20, y = 260 - q * 170; g.strokeText('Z', x, y); g.fillText('Z', x, y); g.globalAlpha = 1; }
    t.needsUpdate = true;
  };
  m.userData.pose(); m.userData.light(1.5); return m;
}
