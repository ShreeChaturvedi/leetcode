'use strict';

// Sorted-half binary search over [4,5,6,7,0,1,2]. The lo/mid/hi arrows move, the sorted
// half is shaded, the in-range test runs in the caption, and the discarded half dims.
// That movement is the lesson. Edit target below to explore the right-sorted branch.
registerAnim('p17-binsearch', (ctx) => {
  const NUMS = [4, 5, 6, 7, 0, 1, 2];
  const N = NUMS.length;

  const W = 640, H = 190;
  const LEFT = 37, CW = 74, GAP = 8, PITCH = CW + GAP;   // cell geometry
  const TOP = 74, CH = 54, BOT = TOP + CH, MIDY = TOP + CH / 2;
  const IDX_Y = 62, LEG_Y = 24;
  const PTIP = 135, PBASE = 143, PSTEM = 158, PLBL = 170;
  const OFF = { lo: -22, mid: 0, hi: 22 };                // lanes so coincident arrows stay apart

  const xl = (i) => LEFT + i * PITCH;                     // cell left edge
  const cx = (i) => LEFT + i * PITCH + CW / 2;            // cell center

  const VAL = 'font:700 18px ui-monospace,monospace';
  const IDX = 'font:11px ui-monospace,monospace;fill:var(--muted)';
  const PTR = 'font:700 11px ui-monospace,monospace';
  const LEG = 'font:10px ui-monospace,monospace;fill:var(--muted)';

  // run the real algorithm, one snapshot per line executed
  function buildStates(target) {
    const states = [];
    let lo = 0, hi = N - 1;
    const push = (o) => states.push(Object.assign(
      { lo, hi, mid: null, sorted: null, hit: null, target }, o));

    push({ line: 4, caption: 'search the whole array. lo = 0, hi = ' + hi + '. target = ' + target + '.' });
    while (lo <= hi) {
      const mid = lo + Math.floor((hi - lo) / 2);
      push({ mid, line: 6, caption: 'mid = lo + (hi - lo)/2 = ' + mid + '. nums[' + mid + '] = ' + NUMS[mid] + '.' });
      if (NUMS[mid] === target) {
        push({ mid, hit: mid, line: 7, caption: 'nums[' + mid + '] = ' + NUMS[mid] + ' equals target. return ' + mid + '.' });
        return states;
      }
      push({ mid, line: 7, caption: 'nums[' + mid + '] = ' + NUMS[mid] + ' != target = ' + target + '. keep searching.' });
      if (NUMS[lo] <= NUMS[mid]) {
        push({ mid, sorted: 'left', line: 8,
          caption: 'nums[lo] = ' + NUMS[lo] + ' <= nums[mid] = ' + NUMS[mid] + ', so the left half [' + lo + '..' + mid + '] is sorted.' });
        const inHalf = NUMS[lo] <= target && target < NUMS[mid];
        push({ mid, sorted: 'left', line: 9,
          caption: 'in the sorted left half? nums[lo]=' + NUMS[lo] + ' <= ' + target + ' && ' + target + ' < nums[mid]=' + NUMS[mid] + ' -> ' + inHalf + '.' });
        if (inHalf) {
          hi = mid - 1;
          push({ line: 9, caption: 'target is in the sorted half. drop the right side, hi = mid - 1 = ' + hi + '.' });
        } else {
          lo = mid + 1;
          push({ line: 10, caption: 'target is not in the sorted half. drop the left side, lo = mid + 1 = ' + lo + '.' });
        }
      } else {
        push({ mid, sorted: 'right', line: 8,
          caption: 'nums[lo] = ' + NUMS[lo] + ' > nums[mid] = ' + NUMS[mid] + ', so the right half [' + mid + '..' + hi + '] is sorted.' });
        const inHalf = NUMS[mid] < target && target <= NUMS[hi];
        push({ mid, sorted: 'right', line: 12,
          caption: 'in the sorted right half? nums[mid]=' + NUMS[mid] + ' < ' + target + ' && ' + target + ' <= nums[hi]=' + NUMS[hi] + ' -> ' + inHalf + '.' });
        if (inHalf) {
          lo = mid + 1;
          push({ line: 12, caption: 'target is in the sorted half. drop the left side, lo = mid + 1 = ' + lo + '.' });
        } else {
          hi = mid - 1;
          push({ line: 13, caption: 'target is not in the sorted half. drop the right side, hi = mid - 1 = ' + hi + '.' });
        }
      }
    }
    push({ line: 16, caption: 'lo > hi, the window is empty. target is not in the array, return -1.' });
    return states;
  }

  function drawLeg(kids, x, label, swatch) {
    kids.push(svg('rect', { x, y: LEG_Y - 9, width: 13, height: 13, rx: 3, style: swatch }));
    kids.push(svg('text', { x: x + 18, y: LEG_Y, style: LEG }, label));
  }

  function render(s) {
    const kids = [];

    // target readout + legend across the top
    kids.push(svg('text', { x: LEFT, y: LEG_Y, style: 'font:600 12px ui-monospace,monospace;fill:var(--ink)' }, 'target = ' + s.target));
    drawLeg(kids, 250, 'sorted half', 'fill:color-mix(in srgb, var(--accent) 20%, transparent);stroke:color-mix(in srgb, var(--accent) 45%, transparent)');
    drawLeg(kids, 378, 'discarded', 'fill:var(--panel);stroke:var(--line);opacity:0.5');
    drawLeg(kids, 486, 'found', 'fill:color-mix(in srgb, var(--ok) 22%, var(--panel));stroke:var(--ok)');

    // sorted-half shading, drawn behind the cells
    if (s.sorted === 'left' || s.sorted === 'right') {
      const a = s.sorted === 'left' ? s.lo : s.mid;
      const b = s.sorted === 'left' ? s.mid : s.hi;
      const x = xl(a) - 5, w = (xl(b) + CW + 5) - x;
      kids.push(svg('rect', { x, y: TOP - 6, width: w, height: CH + 12, rx: 10,
        style: 'fill:color-mix(in srgb, var(--accent) 14%, transparent);stroke:color-mix(in srgb, var(--accent) 40%, transparent);stroke-width:1.5' }));
    }

    // cells: index label, box, value
    for (let i = 0; i < N; ++i) {
      const discarded = i < s.lo || i > s.hi;
      const isMid = s.mid === i, isHit = s.hit === i;
      let stroke = 'var(--line)', sw = 1, fill = 'var(--panel)';
      if (isHit) { stroke = 'var(--ok)'; sw = 2.5; fill = 'color-mix(in srgb, var(--ok) 18%, var(--panel))'; }
      else if (isMid) { stroke = 'var(--accent)'; sw = 2.5; }
      const valCol = isHit ? 'var(--ok)' : discarded ? 'var(--muted)' : 'var(--ink)';
      const cell = [
        svg('text', { x: cx(i), y: IDX_Y, 'text-anchor': 'middle', style: IDX }, i),
        svg('rect', { x: xl(i), y: TOP, width: CW, height: CH, rx: 8, style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }),
        svg('text', { x: cx(i), y: MIDY, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + valCol }, NUMS[i]),
      ];
      kids.push(svg('g', discarded ? { style: 'opacity:0.34' } : {}, cell));
    }

    // lo / mid / hi pointer arrows below the cells, pointing up
    const drawPtr = (label, idx, col) => {
      if (idx == null || idx < 0 || idx >= N) return;
      const px = cx(idx) + OFF[label];
      kids.push(svg('polygon', { points: px + ',' + PTIP + ' ' + (px - 5) + ',' + PBASE + ' ' + (px + 5) + ',' + PBASE, style: 'fill:' + col }));
      kids.push(svg('line', { x1: px, y1: PBASE, x2: px, y2: PSTEM, style: 'stroke:' + col + ';stroke-width:1.5' }));
      kids.push(svg('text', { x: px, y: PLBL, 'text-anchor': 'middle', style: PTR + ';fill:' + col }, label));
    };
    drawPtr('lo', s.lo, 'var(--muted)');
    drawPtr('hi', s.hi, 'var(--muted)');
    if (s.mid != null) drawPtr('mid', s.mid, 'var(--accent)');

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  // play-with-it: swap the target and re-run the search
  const input = h('input', { class: 'mini', type: 'number', value: '0', 'aria-label': 'target value' });
  const run = () => { const t = Number(input.value); if (Number.isFinite(t)) ctx.reset(buildStates(t)); };
  const btn = h('button', { class: 'mini', type: 'button' }, 'search');
  btn.addEventListener('click', run);
  input.addEventListener('keydown', (e) => { if (e.key === 'Enter') run(); });
  const controls = h('div', { style: 'display:flex;align-items:center;gap:6px' },
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 'target'), input, btn);

  return { states: buildStates(0), render, controls };
});
