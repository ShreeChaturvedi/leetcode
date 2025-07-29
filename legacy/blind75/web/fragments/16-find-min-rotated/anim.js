'use strict';

// Binary search for the minimum of a rotated sorted array, comparing nums[mid]
// against the fixed right end nums[hi]. lo/mid/hi arrows and the shrinking window
// are the lesson: the discarded half dims, the two survivors converge on the drop.
registerAnim('p16-binsearch', (ctx) => {
  const BASE = [0, 1, 2, 4, 5, 6, 7];   // sorted, distinct; rotate to make examples
  const DEFAULT_K = 3;                   // rotate left by 3 -> [4,5,6,7,0,1,2]

  const MX = 40, PITCH = 74, CW = 60;    // left margin, cell pitch, cell width
  const NY = 64, NH = 54;                // cell top / height
  const MIDY = NY + NH / 2;              // value center = 91
  const BOT = NY + NH;                   // cell bottom = 118
  const LANE = { lo: -22, mid: 0, hi: 22 };   // horizontal offset so co-located arrows stay apart

  const LBL = 'font:11px ui-monospace,monospace';
  const IDX = 'font:11px ui-monospace,monospace;fill:var(--muted)';
  const VAL = 'font:600 22px ui-monospace,monospace';
  const PTR = 'font:700 12px ui-monospace,monospace';
  const OPL = 'font:700 13px ui-monospace,monospace;fill:var(--accent)';

  const cx = (i) => MX + i * PITCH + CW / 2;

  // rotate BASE left by k
  function rotate(k) {
    const n = BASE.length;
    const kk = ((k % n) + n) % n;
    return BASE.slice(kk).concat(BASE.slice(0, kk));
  }

  // run the real algorithm, one snapshot per executed line
  function buildStates(arr) {
    const states = [];
    const n = arr.length;
    let lo = 0, hi = n - 1, mid = null;
    const push = (o) => states.push(Object.assign({ arr, lo, hi, mid }, o));

    push({ line: 4, phase: 'initlo', mid: null,
      caption: 'lo = 0, the left end of the search window.' });
    push({ line: 5, phase: 'inithi', mid: null,
      caption: 'hi = ' + hi + ', the right end. the minimum sits somewhere in [lo, hi].' });

    while (lo < hi) {
      push({ line: 6, phase: 'check', mid: null,
        caption: 'lo (' + lo + ') < hi (' + hi + '), the window still holds 2+ cells, keep searching.' });
      mid = lo + ((hi - lo) >> 1);
      push({ line: 7, phase: 'mid',
        caption: 'mid = ' + mid + ', the midpoint. compare its value to the right end.' });
      if (arr[mid] > arr[hi]) {
        push({ line: 8, phase: 'cmp', cmp: true,
          caption: 'nums[' + mid + ']=' + arr[mid] + ' > nums[' + hi + ']=' + arr[hi] + '. the drop is to the right, mid and its left are all too big.' });
        lo = mid + 1;
        push({ line: 9, phase: 'branchR',
          caption: 'lo = mid + 1 = ' + lo + '. discard the left half, mid included.' });
      } else {
        push({ line: 8, phase: 'cmp', cmp: false,
          caption: 'nums[' + mid + ']=' + arr[mid] + ' <= nums[' + hi + ']=' + arr[hi] + '. mid could be the minimum, so it stays.' });
        hi = mid;
        push({ line: 11, phase: 'branchL',
          caption: 'hi = mid = ' + hi + '. keep mid, discard everything to its right.' });
      }
    }
    push({ line: 6, phase: 'exit', mid: null,
      caption: 'lo == hi = ' + lo + ', the window is one cell, the loop stops.' });
    push({ line: 14, phase: 'return', mid: null,
      caption: 'return nums[' + lo + '] = ' + arr[lo] + ', the minimum.' });
    return states;
  }

  function render(s) {
    const arr = s.arr, n = arr.length;
    const W = 2 * MX + (n - 1) * PITCH + CW;   // symmetric right margin
    const H = 200;
    const kids = [];
    const found = (s.phase === 'exit' || s.phase === 'return');

    // legend
    const legend = [['compared', 'var(--accent)'], ['discarded', 'var(--muted)'], ['minimum', 'var(--ok)']];
    let lx = 10;
    legend.forEach(([txt, col]) => {
      kids.push(svg('rect', { x: lx, y: 8, width: 12, height: 12, rx: 3,
        style: 'fill:none;stroke:' + col + ';stroke-width:2' }));
      kids.push(svg('text', { x: lx + 18, y: 18, style: LBL + ';fill:var(--muted)' }, txt));
      lx += 100;
    });

    // cells + index labels
    arr.forEach((v, i) => {
      const dimmed = i < s.lo || i > s.hi;
      const isMid = s.mid === i;
      const isHi = i === s.hi;
      const isFound = found && i === s.lo;
      let stroke = 'var(--line)', fill = 'var(--panel)', tcol = 'var(--ink)', sw = 1, dash = null;
      if (isFound) {
        stroke = 'var(--ok)'; tcol = 'var(--ok)'; sw = 2.5;
        fill = 'color-mix(in srgb, var(--ok) 12%, var(--panel))';
      } else if (s.phase === 'cmp' && (isMid || isHi)) {
        stroke = 'var(--accent)'; tcol = 'var(--accent)'; sw = 2.5;
      } else if (s.phase === 'mid' && isMid) {
        stroke = 'var(--accent)'; tcol = 'var(--accent)'; sw = 2;
      } else if (dimmed) {
        tcol = 'var(--muted)'; dash = '3 3';
      }
      kids.push(svg('rect', { x: MX + i * PITCH, y: NY, width: CW, height: NH, rx: 8,
        style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw + (dash ? ';stroke-dasharray:' + dash : '') }));
      kids.push(svg('text', { x: cx(i), y: MIDY, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + tcol }, v));
      kids.push(svg('text', { x: cx(i), y: 58, 'text-anchor': 'middle', style: IDX }, i));
    });

    // comparator bracket between mid and hi during compare
    if (s.phase === 'cmp' && s.mid != null) {
      const xm = cx(s.mid), xh = cx(s.hi), ytop = 44;
      kids.push(svg('line', { x1: xm, y1: ytop, x2: xh, y2: ytop, style: 'stroke:var(--accent);stroke-width:1.5;stroke-dasharray:4 3' }));
      kids.push(svg('line', { x1: xm, y1: ytop, x2: xm, y2: NY - 4, style: 'stroke:var(--accent);stroke-width:1.5' }));
      kids.push(svg('line', { x1: xh, y1: ytop, x2: xh, y2: NY - 4, style: 'stroke:var(--accent);stroke-width:1.5' }));
      const op = s.cmp ? ' > ' : ' <= ';
      kids.push(svg('text', { x: (xm + xh) / 2, y: 38, 'text-anchor': 'middle', style: OPL }, arr[s.mid] + op + arr[s.hi]));
    }

    // pointer arrows below cells, pointing up
    const drawPtr = (label, idx, col) => {
      if (idx == null) return;
      const px = cx(idx) + LANE[label];
      kids.push(svg('polygon', { points: px + ',' + (BOT + 4) + ' ' + (px - 5) + ',' + (BOT + 12) + ' ' + (px + 5) + ',' + (BOT + 12), style: 'fill:' + col }));
      kids.push(svg('line', { x1: px, y1: BOT + 12, x2: px, y2: BOT + 30, style: 'stroke:' + col + ';stroke-width:1.5' }));
      kids.push(svg('text', { x: px, y: BOT + 44, 'text-anchor': 'middle', style: PTR + ';fill:' + col }, label));
    };
    const endCol = found ? 'var(--ok)' : 'var(--ink)';
    drawPtr('lo', s.lo, endCol);
    drawPtr('hi', s.hi, endCol);
    if (s.mid != null) drawPtr('mid', s.mid, 'var(--accent)');

    // "min" tag on the found cell
    if (found) {
      kids.push(svg('text', { x: cx(s.lo), y: NY - 20, 'text-anchor': 'middle', style: 'font:700 12px ui-monospace,monospace;fill:var(--ok)' }, 'min'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  // play-with-it: left-rotate the base array and re-run
  const kInput = h('input', { class: 'mini', type: 'number', value: DEFAULT_K, min: 0, max: BASE.length - 1, 'aria-label': 'rotations' });
  const runBtn = h('button', { class: 'mini', type: 'button' }, 'rotate');
  runBtn.addEventListener('click', () => {
    let k = parseInt(kInput.value, 10);
    if (!Number.isFinite(k)) k = 0;
    ctx.reset(buildStates(rotate(k)));
  });
  const controls = h('div', { style: 'display:flex;align-items:center;gap:6px' },
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 'left-rotate 0-6:'),
    kInput, runBtn);

  return { states: buildStates(rotate(DEFAULT_K)), render, controls };
});
