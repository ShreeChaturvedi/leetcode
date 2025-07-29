'use strict';

registerAnim('p01-hashset', (ctx) => {
  const CELL = 44;
  const GAP = 8;
  const LBL = 'font:10px ui-monospace,monospace;letter-spacing:.08em;fill:var(--muted)';
  const VAL = 'font:16px ui-monospace,monospace;';
  const IDX = 'font:10px ui-monospace,monospace;';

  // run the real algorithm instrumented, one snapshot per step
  function buildStates(nums) {
    const states = [];
    const seen = [];              // insertion-order mirror of the set contents
    const firstAt = new Map();    // value -> index of its first occurrence
    const snap = (extra) => states.push(Object.assign({ nums: nums.slice(), seen: seen.slice() }, extra));
    snap({ i: -1, line: 4, caption: 'seen starts empty. walk left to right, try to insert every value' });
    for (let i = 0; i < nums.length; ++i) {
      const v = nums[i];
      snap({ i, trying: v, line: 6, caption: 'i=' + i + ': try seen.insert(' + v + ')' });
      if (firstAt.has(v)) {
        snap({ i, trying: v, hit: true, dupAt: firstAt.get(v), line: 6,
               caption: 'insert(' + v + ').second is false, ' + v + ' is already in the set. duplicate' });
        snap({ i, trying: v, hit: true, dupAt: firstAt.get(v), done: true, result: true, line: 6,
               caption: 'return true on the spot' + (i + 1 < nums.length ? ', indices after ' + i + ' are never examined' : '') });
        return states;
      }
      firstAt.set(v, i);
      seen.push(v);
      snap({ i, justAdded: v, line: 6, caption: 'insert(' + v + ').second is true, ' + v + ' was unseen, keep going' });
    }
    snap({ i: nums.length, done: true, result: false, line: 8, caption: 'every insert succeeded, no repeats. return false' });
    return states;
  }

  function cellStyle(s, idx) {
    if (s.hit && (idx === s.i || idx === s.dupAt)) return { stroke: 'var(--bad)', ink: 'var(--bad)', width: 2, dash: '' };
    if (idx === s.i) return { stroke: 'var(--accent)', ink: 'var(--accent)', width: 2, dash: '' };
    if (s.done && s.result && idx > s.i) return { stroke: 'var(--line)', ink: 'var(--muted)', width: 1, dash: '3 3' };
    return { stroke: 'var(--line)', ink: 'var(--ink)', width: 1, dash: '' };
  }

  // pure full repaint from one state
  function render(s) {
    const n = s.nums.length;
    const W = Math.max(300, 20 + n * (CELL + GAP));
    const kids = [];
    kids.push(svg('text', { x: 10, y: 12, style: LBL }, 'nums'));
    s.nums.forEach((v, idx) => {
      const x = 10 + idx * (CELL + GAP);
      const c = cellStyle(s, idx);
      kids.push(svg('rect', {
        x, y: 20, width: CELL, height: 34, rx: 5,
        style: 'fill:var(--panel);stroke:' + c.stroke + ';stroke-width:' + c.width + (c.dash ? ';stroke-dasharray:' + c.dash : '')
      }));
      kids.push(svg('text', {
        x: x + CELL / 2, y: 42, 'text-anchor': 'middle', 'dominant-baseline': 'middle',
        style: VAL + 'fill:' + c.ink
      }, v));
      const idxInk = (s.hit && (idx === s.i || idx === s.dupAt)) ? 'var(--bad)'
        : idx === s.i ? 'var(--accent)' : 'var(--muted)';
      kids.push(svg('text', {
        x: x + CELL / 2, y: 68, 'text-anchor': 'middle',
        style: IDX + 'fill:' + idxInk
      }, idx === s.i && !s.done ? 'i=' + idx : idx));
    });
    kids.push(svg('text', { x: 10, y: 96, style: LBL }, 'seen'));
    let xc = 10;
    if (s.seen.length === 0) {
      kids.push(svg('text', { x: xc, y: 122, style: VAL + 'fill:var(--muted)' }, '{ }'));
    } else {
      for (const v of s.seen) {
        const w = 20 + String(v).length * 10;
        const dup = s.hit && v === s.trying;
        const fresh = v === s.justAdded;
        const stroke = dup ? 'var(--bad)' : fresh ? 'var(--ok)' : 'var(--line)';
        const ink = dup ? 'var(--bad)' : fresh ? 'var(--ok)' : 'var(--ink)';
        kids.push(svg('rect', {
          x: xc, y: 104, width: w, height: 26, rx: 13,
          style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + (dup || fresh ? 2 : 1)
        }));
        kids.push(svg('text', {
          x: xc + w / 2, y: 118, 'text-anchor': 'middle', 'dominant-baseline': 'middle',
          style: VAL + 'fill:' + ink
        }, v));
        xc += w + 8;
      }
    }
    if (s.done) {
      kids.push(svg('text', {
        x: 10, y: 158,
        style: 'font:600 13px ui-monospace,monospace;fill:' + (s.result ? 'var(--bad)' : 'var(--ok)')
      }, 'return ' + s.result));
    }
    return svg('svg', { viewBox: '0 0 ' + W + ' 170', style: 'width:100%;height:auto;display:block' }, kids);
  }

  const input = h('input', { class: 'mini', type: 'text', value: '1,3,5,3,7', 'aria-label': 'array values', style: 'width:130px' });
  const apply = () => {
    const vals = input.value.split(',').map(t => Number(t.trim()))
      .filter(x => Number.isFinite(x)).map(x => Math.trunc(x)).slice(0, 10);
    if (vals.length) ctx.reset(buildStates(vals));
  };
  input.addEventListener('keydown', (e) => { if (e.key === 'Enter') apply(); });
  const controls = h('div', { style: 'display:flex;gap:6px;align-items:center;flex-wrap:wrap' },
    input,
    h('button', { class: 'mini', type: 'button', onclick: apply }, 'run'),
    h('button', {
      class: 'mini', type: 'button',
      onclick: () => {
        const len = 5 + Math.floor(Math.random() * 3);
        input.value = Array.from({ length: len }, () => 1 + Math.floor(Math.random() * 9)).join(',');
        apply();
      }
    }, 'randomize'));

  return { states: buildStates([1, 3, 5, 3, 7]), render, controls };
});
