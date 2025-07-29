'use strict';

// Xor-fold missing number on nums = [3,0,1]. Index tokens 0..n and value tokens
// (nums) pair off and vanish as equal pairs cancel (a ^ a = 0); the lone index
// with no matching value is left standing in --ok. The 8-cell bit row is the
// running `missing` accumulator, the bits toggled this step in --accent.
registerAnim('p71-xor', (ctx) => {
  const BITS = 8;
  const W = 600, H = 236, PAD = 16, LABX = 58;
  const IY = 40, VY = 98, BY = 160, TH = 34, BH = 30;
  const BCW = 24, BGAP = 6;

  const bitWords = (bits) => {
    if (bits.length === 0) return '';
    if (bits.length === 1) return 'bit ' + bits[0];
    if (bits.length === 2) return 'bits ' + bits[0] + ' and ' + bits[1];
    return 'bits ' + bits.slice(0, -1).join(', ') + ', and ' + bits[bits.length - 1];
  };

  // run the real algorithm, one snapshot per line executed
  function buildStates(nums) {
    const n = nums.length;
    const idxList = [];
    for (let j = 0; j <= n; ++j) idxList.push({ id: 'i' + j, kind: 'idx', val: j, slot: j });
    const valList = [];
    for (let j = 0; j < n; ++j) valList.push({ id: 'v' + j, kind: 'val', val: nums[j], slot: j });

    const status = {};
    idxList.forEach((t) => { status[t.id] = 'wait'; });
    valList.forEach((t) => { status[t.id] = 'wait'; });
    const pendingByVal = {};
    let acc = 0;
    const states = [];

    const bitsOf = (v) => { const b = []; for (let p = 0; p < BITS; ++p) if ((v >> p) & 1) b.push(p); return b; };
    const snap = (o) => states.push(Object.assign(
      { acc, status: Object.assign({}, status), fold: null, active: [], survivor: null, idxList, valList, n }, o));

    const willCancel = (t) => pendingByVal[t.val] != null;
    const applyFold = (t) => {
      acc ^= t.val;
      if (pendingByVal[t.val] != null) {
        status[pendingByVal[t.val]] = 'cancel';
        status[t.id] = 'cancel';
        delete pendingByVal[t.val];
      } else {
        status[t.id] = 'pending';
        pendingByVal[t.val] = t.id;
      }
    };
    const doFold = (t, line, src) => {
      const wc = willCancel(t);
      const bits = bitsOf(t.val);
      applyFold(t);
      let cap;
      if (wc) cap = 'xor ' + src + '. it pairs the ' + t.val + ' already folded, a ^ a = 0, both cancel. missing = ' + acc + '.';
      else if (t.val === 0) cap = 'xor ' + src + '. a ^ 0 = a, nothing changes. missing = ' + acc + '.';
      else cap = 'xor ' + src + '. ' + bitWords(bits) + ' toggled, missing = ' + acc + '.';
      snap({ line, fold: t.id, active: bits, caption: cap });
    };

    // seed missing with index n (the one index the loop never visits)
    const seed = idxList[n];
    applyFold(seed);
    snap({ line: 4, fold: seed.id, active: bitsOf(seed.val),
      caption: 'seed missing with n = ' + n + ', the one index the loop never reaches. missing = ' + acc + '.' });

    for (let j = 0; j < n; ++j) {
      snap({ line: 5, caption: 'i = ' + j + '. fold in index ' + j + ' and value nums[' + j + '] = ' + nums[j] + '.' });
      doFold(idxList[j], 6, 'index ' + j);
      doFold(valList[j], 7, 'nums[' + j + '] = ' + nums[j]);
    }

    snap({ line: 5, caption: 'i reaches n = ' + n + ', the loop ends. every matched pair canceled to 0.' });
    let survId = null;
    idxList.concat(valList).forEach((t) => { if (status[t.id] === 'pending') survId = t.id; });
    if (survId != null) status[survId] = 'survivor';
    snap({ line: 9, survivor: survId,
      caption: 'return missing = ' + acc + '. index ' + acc + ' had no matching value, so it is the answer.' });
    return states;
  }

  // pure full repaint from one state
  function render(s) {
    const kids = [];
    const CONTENTW = W - PAD - LABX;

    // legend
    const legend = [['folded', 'var(--ink)'], ['cancelled', 'var(--muted)'], ['survivor', 'var(--ok)'], ['xor bit', 'var(--accent)']];
    let lx = 12;
    legend.forEach(([txt, col]) => {
      kids.push(svg('rect', { x: lx, y: 6, width: 11, height: 11, rx: 2, style: 'fill:none;stroke:' + col + ';stroke-width:2' }));
      kids.push(svg('text', { x: lx + 16, y: 15, style: 'font:9px ui-monospace,monospace;fill:var(--muted)' }, txt));
      lx += txt.length * 6 + 30;
    });

    // running accumulator badge, top right
    const hot = s.survivor != null;
    const bw = 128, bx = W - PAD - bw;
    kids.push(svg('rect', { x: bx, y: 6, width: bw, height: 26, rx: 6,
      style: 'fill:var(--panel);stroke:' + (hot ? 'var(--ok)' : 'var(--line)') + ';stroke-width:' + (hot ? 2 : 1) }));
    kids.push(svg('text', { x: bx + bw / 2, y: 19, 'text-anchor': 'middle', 'dominant-baseline': 'central',
      style: 'font:600 13px ui-monospace,monospace;fill:' + (hot ? 'var(--ok)' : 'var(--ink)') }, 'missing = ' + s.acc));

    // row labels
    const rowLabel = (txt, cy) => kids.push(svg('text', { x: 12, y: cy, style: 'font:10px ui-monospace,monospace;fill:var(--muted)' }, txt));
    rowLabel('idx', IY + TH / 2 + 4);
    rowLabel('val', VY + TH / 2 + 4);
    rowLabel('missing', BY + BH / 2 + 4);

    const rowLayout = (count) => {
      const TW = count <= 5 ? 46 : count <= 8 ? 38 : 32;
      const GAP = 12;
      const total = count * TW + (count - 1) * GAP;
      const startX = LABX + Math.max(0, (CONTENTW - total) / 2);
      return { TW, GAP, startX };
    };
    const centerX = (lay, j) => lay.startX + j * (lay.TW + lay.GAP) + lay.TW / 2;

    const drawToken = (t, cx, top, TW) => {
      const st = (t.id === s.fold) ? 'fold' : s.status[t.id];
      let stroke = 'var(--line)', ink = 'var(--muted)', wdt = 1, op = 1;
      if (st === 'fold') { stroke = 'var(--accent)'; ink = 'var(--accent)'; wdt = 2.5; }
      else if (st === 'pending') { stroke = 'var(--ink)'; ink = 'var(--ink)'; wdt = 1.5; }
      else if (st === 'cancel') { stroke = 'var(--line)'; ink = 'var(--muted)'; wdt = 1; op = 0.45; }
      else if (st === 'survivor') { stroke = 'var(--ok)'; ink = 'var(--ok)'; wdt = 2.5; }
      const left = cx - TW / 2;
      kids.push(svg('rect', { x: left, y: top, width: TW, height: TH, rx: 7,
        style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + wdt + ';opacity:' + op }));
      kids.push(svg('text', { x: cx, y: top + TH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: 'font:600 16px ui-monospace,monospace;fill:' + ink + ';opacity:' + op }, t.val));
      if (st === 'cancel') kids.push(svg('line', { x1: left + 6, y1: top + TH / 2, x2: left + TW - 6, y2: top + TH / 2,
        style: 'stroke:var(--muted);stroke-width:1.5;opacity:0.7' }));
      if (st === 'survivor') kids.push(svg('text', { x: cx, y: top - 5, 'text-anchor': 'middle',
        style: 'font:600 10px ui-monospace,monospace;fill:var(--ok)' }, 'answer'));
    };

    const idxLay = rowLayout(s.idxList.length);
    s.idxList.forEach((t) => drawToken(t, centerX(idxLay, t.slot), IY, idxLay.TW));
    const valLay = rowLayout(s.valList.length);
    s.valList.forEach((t) => drawToken(t, centerX(valLay, t.slot), VY, valLay.TW));

    // accumulator bit row, active bits in --accent
    const bitTotal = BITS * BCW + (BITS - 1) * BGAP;
    const bitStart = LABX + Math.max(0, (CONTENTW - bitTotal) / 2);
    const cellLeft = (p) => bitStart + (BITS - 1 - p) * (BCW + BGAP);
    for (let p = BITS - 1; p >= 0; --p) {
      const bit = (s.acc >> p) & 1;
      const active = s.active.indexOf(p) !== -1;
      const stroke = active ? 'var(--accent)' : 'var(--line)';
      const ink = active ? 'var(--accent)' : (bit ? 'var(--ink)' : 'var(--muted)');
      const lft = cellLeft(p);
      kids.push(svg('rect', { x: lft, y: BY, width: BCW, height: BH, rx: 5,
        style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + (active ? 2 : 1) }));
      kids.push(svg('text', { x: lft + BCW / 2, y: BY + BH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: 'font:600 16px ui-monospace,monospace;fill:' + ink }, bit));
      kids.push(svg('text', { x: lft + BCW / 2, y: BY + BH + 11, 'text-anchor': 'middle',
        style: 'font:8px ui-monospace,monospace;fill:var(--muted)' }, p));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  // play-with-it: preset arrays plus a randomizer that drops one value from 0..n
  const randNums = () => {
    const n = 3 + Math.floor(Math.random() * 5);   // n in 3..7
    const arr = [];
    for (let k = 0; k <= n; ++k) arr.push(k);
    arr.splice(Math.floor(Math.random() * (n + 1)), 1);
    for (let k = arr.length - 1; k > 0; --k) {
      const r = Math.floor(Math.random() * (k + 1));
      const tmp = arr[k]; arr[k] = arr[r]; arr[r] = tmp;
    }
    return arr;
  };
  const presets = [[3, 0, 1], [0, 1], [9, 6, 4, 2, 3, 5, 7, 0, 1]];
  const controls = h('div', { style: 'display:flex;gap:6px;align-items:center;flex-wrap:wrap' },
    h('span', { style: 'font:10px ui-monospace,monospace;color:var(--muted)' }, 'try:'),
    ...presets.map((p) => h('button', { class: 'mini', type: 'button', onclick: () => ctx.reset(buildStates(p)) }, '[' + p.join(',') + ']')),
    h('button', { class: 'mini', type: 'button', onclick: () => ctx.reset(buildStates(randNums())) }, 'randomize'));

  return { states: buildStates([3, 0, 1]), render, controls };
});
