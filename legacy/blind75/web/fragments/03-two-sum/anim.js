'use strict';

registerAnim('p03-hashmap', (ctx) => {
  const NUMS = [2, 11, 7, 15, 3, 9];
  const CELL = 44;
  const GAP = 8;
  const LBL = 'font:10px ui-monospace,monospace;letter-spacing:.08em;fill:var(--muted)';
  const VAL = 'font:16px ui-monospace,monospace;';
  const IDX = 'font:10px ui-monospace,monospace;';
  const RO = 'font:12px ui-monospace,monospace;';

  // run the real one-pass algorithm instrumented, one snapshot per moment
  function buildStates(nums, target) {
    const states = [];
    const map = [];   // insertion-order [value, index] rows, mirrors the unordered_map
    const snap = (extra) => states.push(Object.assign(
      { nums: nums.slice(), target, map: map.map(r => r.slice()) }, extra));
    snap({ i: -1, phase: 'start', line: 3,
           caption: 'seen starts empty. every element asks the map for its partner before recording itself' });
    for (let i = 0; i < nums.length; ++i) {
      const need = target - nums[i];
      snap({ i, need, phase: 'need', line: 5,
             caption: 'i=' + i + ': need = ' + target + ' - ' + nums[i] + ' = ' + need + ', does seen hold ' + need + '?' });
      const hit = map.findIndex(r => r[0] === need);
      if (hit !== -1) {
        snap({ i, need, phase: 'hit', hitRow: hit, hitIdx: map[hit][1], line: 6,
               caption: 'seen has ' + need + ' at index ' + map[hit][1] + '. partner found' });
        snap({ i, need, phase: 'done', hitRow: hit, hitIdx: map[hit][1], ret: [map[hit][1], i], line: 7,
               caption: 'return {' + map[hit][1] + ', ' + i + '}. one pass, each element hashed at most twice' });
        return states;
      }
      snap({ i, need, phase: 'miss', line: 6,
             caption: 'no ' + need + ' in seen, the partner of ' + nums[i] + ' has not appeared yet' });
      map.push([nums[i], i]);
      snap({ i, need, phase: 'insert', justRow: map.length - 1, line: 9,
             caption: 'record ' + nums[i] + ' -> ' + i + ' after the lookup, so ' + nums[i] + ' cannot answer for itself' });
    }
    snap({ i: nums.length, phase: 'none', line: 11,
           caption: 'no pair sums to ' + target + '. off the problem contract (exactly one answer promised), return { }' });
    return states;
  }

  function cellStyle(s, idx) {
    const hit = s.phase === 'hit' || s.phase === 'done';
    if (hit && (idx === s.i || idx === s.hitIdx)) return { stroke: 'var(--ok)', ink: 'var(--ok)', w: 2 };
    if (idx === s.i) return { stroke: 'var(--accent)', ink: 'var(--accent)', w: 2 };
    return { stroke: 'var(--line)', ink: 'var(--ink)', w: 1 };
  }

  // pure full repaint from one state
  function render(s) {
    const n = s.nums.length;
    const mapX = 10 + n * (CELL + GAP) + 34;
    const W = mapX + 150;
    const kids = [];
    kids.push(svg('text', { x: 10, y: 12, style: LBL }, 'nums'));
    s.nums.forEach((v, idx) => {
      const x = 10 + idx * (CELL + GAP);
      const c = cellStyle(s, idx);
      kids.push(svg('rect', {
        x, y: 20, width: CELL, height: 34, rx: 5,
        style: 'fill:var(--panel);stroke:' + c.stroke + ';stroke-width:' + c.w
      }));
      kids.push(svg('text', {
        x: x + CELL / 2, y: 42, 'text-anchor': 'middle', 'dominant-baseline': 'middle',
        style: VAL + 'fill:' + c.ink
      }, v));
      kids.push(svg('text', {
        x: x + CELL / 2, y: 68, 'text-anchor': 'middle',
        style: IDX + 'fill:' + (idx === s.i ? c.ink : 'var(--muted)')
      }, idx === s.i ? 'i=' + idx : idx));
    });
    kids.push(svg('text', { x: 10, y: 100, style: RO + 'fill:var(--muted)' }, 'target = ' + s.target));
    if (s.need !== undefined) {
      const needInk = (s.phase === 'hit' || s.phase === 'done') ? 'var(--ok)' : 'var(--accent)';
      kids.push(svg('text', { x: 10, y: 122, style: RO + 'fill:' + needInk },
        'need = ' + s.target + ' - ' + s.nums[s.i] + ' = ' + s.need));
    }
    if (s.phase === 'done') {
      kids.push(svg('text', { x: 10, y: 150, style: 'font:600 13px ui-monospace,monospace;fill:var(--ok)' },
        'return {' + s.ret[0] + ', ' + s.ret[1] + '}'));
    }
    if (s.phase === 'none') {
      kids.push(svg('text', { x: 10, y: 150, style: 'font:600 13px ui-monospace,monospace;fill:var(--bad)' },
        'return { }'));
    }
    kids.push(svg('text', { x: mapX, y: 12, style: LBL }, 'seen: value -> index'));
    if (s.map.length === 0) {
      kids.push(svg('text', { x: mapX, y: 38, style: VAL + 'fill:var(--muted)' }, '{ }'));
    } else {
      s.map.forEach((r, ri) => {
        const y = 20 + ri * 28;
        const isHit = (s.phase === 'hit' || s.phase === 'done') && ri === s.hitRow;
        const isNew = s.phase === 'insert' && ri === s.justRow;
        const stroke = isHit ? 'var(--ok)' : isNew ? 'var(--accent)' : 'var(--line)';
        const ink = isHit ? 'var(--ok)' : isNew ? 'var(--accent)' : 'var(--ink)';
        kids.push(svg('rect', {
          x: mapX, y, width: 120, height: 26, rx: 4,
          style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + (isHit || isNew ? 2 : 1)
        }));
        kids.push(svg('text', {
          x: mapX + 12, y: y + 13, 'dominant-baseline': 'middle',
          style: VAL + 'fill:' + ink
        }, r[0] + ' -> ' + r[1]));
      });
    }
    return svg('svg', { viewBox: '0 0 ' + W + ' 162', style: 'width:100%;height:auto;display:block' }, kids);
  }

  // play with it: retarget the same array, watch the hit move or vanish
  const input = h('input', { class: 'mini', type: 'text', value: '20', inputmode: 'numeric', 'aria-label': 'target' });
  const apply = () => {
    let t = Math.trunc(Number(input.value.trim()));
    if (!Number.isFinite(t)) return;
    t = Math.max(-9999, Math.min(9999, t));
    input.value = String(t);
    ctx.reset(buildStates(NUMS, t));
  };
  input.addEventListener('keydown', (e) => { if (e.key === 'Enter') apply(); });
  const controls = h('div', { style: 'display:flex;gap:6px;align-items:center;flex-wrap:wrap' },
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 'target'),
    input,
    h('button', { class: 'mini', type: 'button', onclick: apply }, 'set target'),
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 'try 9, 22, or 100'));

  return { states: buildStates(NUMS, 20), render, controls };
});
