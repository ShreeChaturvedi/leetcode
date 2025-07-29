'use strict';

// n & (n - 1) drops the lowest set bit. 8 bit cells for n; each pass locates the
// lowest set bit (--accent), shows the n-1 borrow ripple (--warn), then the AND
// wiping that bit while the count badge ticks. Only bits and the badge move.
registerAnim('p68-bits', (ctx) => {
  const BITS = 8;
  const CELL = 40, CH = 40, GAP = 8;
  const X0 = 70, TOPY = 46, IDXY = 100, SUBY = 116;
  const W = X0 + BITS * CELL + (BITS - 1) * GAP + 16;   // 462
  const H = 170;

  const RLBL  = 'font:600 13px ui-monospace,monospace;fill:var(--muted)';
  const BIT   = 'font:600 18px ui-monospace,monospace';
  const IDX   = 'font:9px ui-monospace,monospace;fill:var(--muted)';
  const PTR   = 'font:700 10px ui-monospace,monospace';
  const BADGE = 'font:600 13px ui-monospace,monospace';

  const toBits = (v) => { const b = []; for (let i = 0; i < BITS; ++i) b.push((v >> i) & 1); return b; };
  const fmt = (v) => '0b' + (v & 0xff).toString(2).padStart(BITS, '0');
  const popcount = (v) => { let c = 0; for (let i = 0; i < BITS; ++i) c += (v >> i) & 1; return c; };
  const lowestSet = (v) => { for (let i = 0; i < BITS; ++i) if ((v >> i) & 1) return i; return -1; };

  // run the real algorithm, one snapshot per line executed
  function buildStates(n0) {
    const states = [];
    let n = n0, count = 0;
    const push = (o) => states.push(Object.assign({ n: toBits(n), count, lowbit: -1, sub: null }, o));

    push({ line: 4, phase: 'init',
      caption: 'n = ' + fmt(n0) + ', ' + popcount(n0) + ' bits set. count starts at 0.' });

    while (n !== 0) {
      const lb = lowestSet(n);
      push({ line: 5, phase: 'check', lowbit: lb,
        caption: 'n != 0, enter the loop. lowest set bit is at position ' + lb + ', value ' + (1 << lb) + '.' });

      const nm1 = n - 1;
      push({ line: 6, phase: 'borrow', lowbit: lb, sub: toBits(nm1),
        caption: 'n - 1 = ' + fmt(nm1) + '. the borrow flips bit ' + lb + ' to 0 and every 0 below it to 1.' });

      n = n & nm1;
      push({ line: 6, phase: 'and', cleared: lb,
        caption: 'n &= n - 1 keeps only shared bits, so bit ' + lb + ' is wiped. n = ' + fmt(n) + '.' });

      count += 1;
      push({ line: 7, phase: 'count',
        caption: '++count, ' + count + ' set bit' + (count === 1 ? '' : 's') + ' tallied so far.' });
    }

    push({ line: 5, phase: 'checkfail',
      caption: 'n is 0 now, the while condition fails, the loop ends.' });
    push({ line: 9, phase: 'return',
      caption: 'return count = ' + count + ', the number of set bits.' });
    return states;
  }

  // pure full repaint from one state
  function render(s) {
    const kids = [];
    const leftX   = (p) => X0 + ((BITS - 1) - p) * (CELL + GAP);
    const centerX = (p) => leftX(p) + CELL / 2;

    // row label + count badge
    kids.push(svg('text', { x: 12, y: TOPY + CH / 2 + 5, style: RLBL }, 'n'));
    const badgeHot = s.phase === 'count' || s.phase === 'return';
    const bx = W - 132;
    kids.push(svg('rect', { x: bx, y: 8, width: 122, height: 27, rx: 6,
      style: 'fill:var(--panel);stroke:' + (badgeHot ? 'var(--ok)' : 'var(--line)') + ';stroke-width:' + (badgeHot ? 2 : 1) }));
    kids.push(svg('text', { x: bx + 61, y: 22, 'text-anchor': 'middle', 'dominant-baseline': 'central',
      style: BADGE + ';fill:' + (badgeHot ? 'var(--ok)' : 'var(--ink)') }, 'count = ' + s.count));

    // top row: current n
    for (let p = BITS - 1; p >= 0; --p) {
      const bit = s.n[p];
      let stroke = 'var(--line)', ink = bit ? 'var(--ink)' : 'var(--muted)', wdt = 1;
      if (p === s.lowbit) { stroke = 'var(--accent)'; ink = 'var(--accent)'; wdt = 2; }
      else if (s.phase === 'and' && p === s.cleared) { stroke = 'var(--ok)'; ink = 'var(--ok)'; wdt = 2; }
      kids.push(svg('rect', { x: leftX(p), y: TOPY, width: CELL, height: CH, rx: 6,
        style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + wdt }));
      kids.push(svg('text', { x: centerX(p), y: TOPY + CH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: BIT + ';fill:' + ink }, bit));
      kids.push(svg('text', { x: centerX(p), y: IDXY, 'text-anchor': 'middle', style: IDX }, p));
    }

    // pointer to the located lowest set bit
    if ((s.phase === 'check' || s.phase === 'borrow') && s.lowbit >= 0) {
      const px = centerX(s.lowbit);
      kids.push(svg('text', { x: px, y: TOPY - 16, 'text-anchor': 'middle', style: PTR + ';fill:var(--accent)' }, 'lowest'));
      kids.push(svg('polygon', {
        points: px + ',' + (TOPY - 3) + ' ' + (px - 5) + ',' + (TOPY - 11) + ' ' + (px + 5) + ',' + (TOPY - 11),
        style: 'fill:var(--accent)' }));
    }

    // n-1 row during the borrow, changed bits highlighted (the ripple)
    if (s.sub) {
      kids.push(svg('text', { x: 12, y: SUBY + CH / 2 + 5, style: RLBL }, 'n-1'));
      kids.push(svg('text', { x: 44, y: (TOPY + CH + SUBY) / 2 + 4, 'text-anchor': 'middle',
        style: RLBL + ';fill:var(--muted)' }, '&'));
      for (let p = BITS - 1; p >= 0; --p) {
        const bit = s.sub[p];
        const changed = s.sub[p] !== s.n[p];
        const stroke = changed ? 'var(--warn)' : 'var(--line)';
        const ink = changed ? 'var(--warn)' : (bit ? 'var(--ink)' : 'var(--muted)');
        kids.push(svg('rect', { x: leftX(p), y: SUBY, width: CELL, height: CH, rx: 6,
          style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + (changed ? 2 : 1) }));
        kids.push(svg('text', { x: centerX(p), y: SUBY + CH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central',
          style: BIT + ';fill:' + ink }, bit));
      }
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  // play-with-it: any 8-bit value, decimal or 0b-prefixed
  const input = h('input', { class: 'mini', type: 'text', value: '180', 'aria-label': 'value 0 to 255', style: 'width:96px' });
  const apply = () => {
    const raw = input.value.trim();
    let v = /^0b[01]+$/i.test(raw) ? parseInt(raw.slice(2), 2) : Number(raw);
    if (!Number.isFinite(v)) return;
    v = Math.max(0, Math.min(255, Math.trunc(v)));
    input.value = String(v);
    ctx.reset(buildStates(v));
  };
  input.addEventListener('keydown', (e) => { if (e.key === 'Enter') apply(); });
  const controls = h('div', { style: 'display:flex;gap:6px;align-items:center;flex-wrap:wrap' },
    input,
    h('button', { class: 'mini', type: 'button', onclick: apply }, 'run'),
    h('button', {
      class: 'mini', type: 'button',
      onclick: () => { input.value = String(Math.floor(Math.random() * 256)); apply(); }
    }, 'randomize'));

  return { states: buildStates(0b10110100), render, controls };
});
