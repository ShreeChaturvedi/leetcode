'use strict';

registerAnim('p05-buckets', (ctx) => {
  const CELL = 40;
  const GAP = 8;
  const CHIP = 22;
  const LBL = 'font:10px ui-monospace,monospace;letter-spacing:.08em;fill:var(--muted)';
  const VAL = 'font:16px ui-monospace,monospace;';
  const IDX = 'font:10px ui-monospace,monospace;';

  // run the real algorithm instrumented, one snapshot per step
  function buildStates(nums, k) {
    const n = nums.length;
    const states = [];
    const counts = new Map();
    const buckets = Array.from({ length: n + 1 }, () => []);
    const push = (extra) => states.push(Object.assign({
      nums: nums.slice(), k, n,
      counts: [...counts.entries()],
      buckets: buckets.map(b => b.slice()),
      picked: [],
    }, extra));

    push({ phase: 'count', i: -1, line: 5, caption: 'k=' + k + '. count first: one pass, ++counts[num] per element' });
    for (let i = 0; i < n; ++i) {
      const v = nums[i];
      counts.set(v, (counts.get(v) || 0) + 1);
      push({
        phase: 'count', i, bump: v, line: 5,
        caption: 'i=' + i + ': ++counts[' + v + '], ' + v + ' seen ' + counts.get(v) + (counts.get(v) === 1 ? ' time' : ' times')
      });
    }
    push({
      phase: 'drop', line: 7,
      caption: 'make ' + (n + 1) + ' buckets for frequencies 0..' + n + '. one value can fill the whole array, so index ' + n + ' must exist'
    });
    for (const [v, c] of counts) {
      buckets[c].push(v);
      push({
        phase: 'drop', dropV: v, dropC: c, line: 8,
        caption: v + ' occurs ' + c + (c === 1 ? ' time' : ' times') + ', drop it into buckets[' + c + ']'
      });
    }
    const picked = [];
    let c = n;
    while (picked.length < k && c >= 1) {
      if (buckets[c].length === 0) {
        const hi = c;
        while (c >= 1 && buckets[c].length === 0) --c;
        const lo = c + 1;
        push({
          phase: 'walk', wHi: hi, wLo: lo, picked: picked.slice(), line: 12,
          caption: (hi === lo ? 'buckets[' + hi + '] is empty' : 'buckets[' + hi + '..' + lo + '] are empty') + ', keep walking down'
        });
      } else {
        for (const v of buckets[c]) {
          if (picked.length === k) break;
          picked.push(v);
          push({
            phase: 'walk', wHi: c, wLo: c, just: v, picked: picked.slice(), line: 14,
            caption: 'buckets[' + c + '] holds ' + v + ', take it, picked ' + picked.length + ' of ' + k
              + (picked.length === k ? ', stop' : '')
          });
        }
        --c;
      }
    }
    push({
      phase: 'done', picked: picked.slice(), line: 15,
      caption: 'return [' + picked.join(', ') + ']. count, drop, and walk are each one linear pass. O(n)'
    });

    const maxStack = Math.max(1, ...buckets.map(b => b.length));
    for (const s of states) s.maxStack = maxStack;
    return states;
  }

  // pure full repaint from one state
  function render(s) {
    const n = s.n;
    const numsW = 10 + n * (CELL + GAP);
    const bktsW = 10 + (n + 1) * (CELL + GAP);
    const W = Math.max(320, numsW, bktsW) + 4;
    const colH = s.maxStack * (CHIP + 4) + 8;
    const yBktTop = 158;
    const yIdx = yBktTop + colH + 14;
    const yPick = yIdx + 22;
    const H = yPick + 42;
    const kids = [];

    // nums row
    kids.push(svg('text', { x: 10, y: 12, style: LBL }, 'nums'));
    s.nums.forEach((v, idx) => {
      const x = 10 + idx * (CELL + GAP);
      const cur = s.phase === 'count' && idx === s.i;
      const spent = s.phase !== 'count';
      kids.push(svg('rect', {
        x, y: 20, width: CELL, height: 30, rx: 5,
        style: 'fill:var(--panel);stroke:' + (cur ? 'var(--accent)' : 'var(--line)') + ';stroke-width:' + (cur ? 2 : 1)
      }));
      kids.push(svg('text', {
        x: x + CELL / 2, y: 36, 'text-anchor': 'middle', 'dominant-baseline': 'middle',
        style: VAL + 'fill:' + (cur ? 'var(--accent)' : spent ? 'var(--muted)' : 'var(--ink)')
      }, v));
      kids.push(svg('text', {
        x: x + CELL / 2, y: 64, 'text-anchor': 'middle',
        style: IDX + 'fill:' + (cur ? 'var(--accent)' : 'var(--muted)')
      }, cur ? 'i=' + idx : idx));
    });

    // counts row
    kids.push(svg('text', { x: 10, y: 88, style: LBL }, 'counts'));
    if (s.counts.length === 0) {
      kids.push(svg('text', { x: 10, y: 109, style: VAL + 'fill:var(--muted)' }, '{ }'));
    } else {
      let xc = 10;
      for (const [v, c] of s.counts) {
        const label = v + '\u00d7' + c;   // multiplication sign, renders as 1x3 style chips
        const w = 16 + label.length * 10;
        const hot = (s.phase === 'count' && s.bump === v) || (s.phase === 'drop' && s.dropV === v);
        kids.push(svg('rect', {
          x: xc, y: 96, width: w, height: CHIP + 2, rx: 11,
          style: 'fill:var(--panel);stroke:' + (hot ? 'var(--accent)' : 'var(--line)') + ';stroke-width:' + (hot ? 2 : 1)
        }));
        kids.push(svg('text', {
          x: xc + w / 2, y: 108, 'text-anchor': 'middle', 'dominant-baseline': 'middle',
          style: VAL + 'fill:' + (hot ? 'var(--accent)' : 'var(--ink)')
        }, label));
        xc += w + 8;
      }
    }

    // buckets row (index = frequency)
    if (s.phase !== 'count') {
      kids.push(svg('text', { x: 10, y: 150, style: LBL }, 'buckets (index = frequency)'));
      for (let b = 0; b <= n; ++b) {
        const x = 10 + b * (CELL + GAP);
        const inWalk = s.phase === 'walk' && b >= s.wLo && b <= s.wHi;
        const passed = s.phase === 'walk' && b > s.wHi;
        const recv = s.phase === 'drop' && b === s.dropC;
        kids.push(svg('rect', {
          x, y: yBktTop, width: CELL, height: colH, rx: 5,
          style: 'fill:none;stroke:' + (inWalk || recv ? 'var(--accent)' : 'var(--line)')
            + ';stroke-width:' + (inWalk || recv ? 2 : 1) + (passed ? ';stroke-dasharray:3 3' : '')
        }));
        s.buckets[b].forEach((v, j) => {
          const chipY = yBktTop + colH - 4 - CHIP - j * (CHIP + 4);
          const isPicked = (s.phase === 'walk' || s.phase === 'done') && s.picked.includes(v);
          const isDrop = s.phase === 'drop' && s.dropV === v && b === s.dropC;
          const stroke = isPicked ? 'var(--ok)' : isDrop ? 'var(--accent)' : 'var(--line)';
          const ink = isPicked ? 'var(--ok)' : isDrop ? 'var(--accent)' : 'var(--ink)';
          kids.push(svg('rect', {
            x: x + 4, y: chipY, width: CELL - 8, height: CHIP, rx: 4,
            style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + (isPicked || isDrop ? 2 : 1)
          }));
          kids.push(svg('text', {
            x: x + CELL / 2, y: chipY + CHIP / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'middle',
            style: VAL + 'fill:' + ink
          }, v));
        });
        kids.push(svg('text', {
          x: x + CELL / 2, y: yIdx, 'text-anchor': 'middle',
          style: IDX + 'fill:' + (inWalk ? 'var(--accent)' : 'var(--muted)')
        }, b));
      }
    }

    // picked row
    if (s.phase === 'walk' || s.phase === 'done') {
      kids.push(svg('text', { x: 10, y: yPick, style: LBL }, 'picked (' + s.picked.length + '/' + s.k + ')'));
      let xp = 10;
      if (s.picked.length === 0) {
        kids.push(svg('text', { x: xp, y: yPick + 22, style: VAL + 'fill:var(--muted)' }, '[ ]'));
      } else {
        for (const v of s.picked) {
          const w = 16 + String(v).length * 10;
          kids.push(svg('rect', {
            x: xp, y: yPick + 8, width: w, height: CHIP + 2, rx: 5,
            style: 'fill:var(--panel);stroke:var(--ok);stroke-width:2'
          }));
          kids.push(svg('text', {
            x: xp + w / 2, y: yPick + 20, 'text-anchor': 'middle', 'dominant-baseline': 'middle',
            style: VAL + 'fill:var(--ok)'
          }, v));
          xp += w + 8;
        }
        if (s.phase === 'done') {
          kids.push(svg('text', {
            x: xp + 6, y: yPick + 23,
            style: 'font:600 12px ui-monospace,monospace;fill:var(--ok)'
          }, 'return'));
        }
      }
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  const arrIn = h('input', { class: 'mini', type: 'text', value: '1,1,1,2,2,3', 'aria-label': 'array values', style: 'width:130px' });
  const kIn = h('input', { class: 'mini', type: 'text', value: '2', 'aria-label': 'k', style: 'width:38px' });
  const apply = () => {
    const vals = arrIn.value.split(',').map(t => Number(t.trim()))
      .filter(x => Number.isFinite(x)).map(x => Math.trunc(x)).slice(0, 8);
    if (!vals.length) return;
    const distinct = new Set(vals).size;
    let k = Math.trunc(Number(kIn.value));
    if (!Number.isFinite(k) || k < 1) k = 1;
    if (k > distinct) k = distinct;
    kIn.value = k;
    ctx.reset(buildStates(vals, k));
  };
  arrIn.addEventListener('keydown', (e) => { if (e.key === 'Enter') apply(); });
  kIn.addEventListener('keydown', (e) => { if (e.key === 'Enter') apply(); });
  const controls = h('div', { style: 'display:flex;gap:6px;align-items:center;flex-wrap:wrap' },
    arrIn,
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 'k='),
    kIn,
    h('button', { class: 'mini', type: 'button', onclick: apply }, 'run'),
    h('button', {
      class: 'mini', type: 'button',
      onclick: () => {
        const len = 6 + Math.floor(Math.random() * 3);
        const vals = Array.from({ length: len }, () => 1 + Math.floor(Math.random() * 4));
        arrIn.value = vals.join(',');
        kIn.value = 1 + Math.floor(Math.random() * Math.min(3, new Set(vals).size));
        apply();
      }
    }, 'randomize'));

  return { states: buildStates([1, 1, 1, 2, 2, 3], 2), render, controls };
});
