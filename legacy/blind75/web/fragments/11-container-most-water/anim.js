'use strict';

// Two-pointer greedy on heights [1,8,6,2,5,4,8,3,7]. The two chosen walls hold a pool
// capped by the SHORTER wall. Each step drops that shorter wall and steps its pointer
// inward. The pointer movement and the shrinking pool are the lesson.
registerAnim('p11-water', (ctx) => {
  const H = [1, 8, 6, 2, 5, 4, 8, 3, 7];
  const N = H.length;

  const BW = 42, PITCH = 64, X0 = 40;   // bar width, slot pitch, left margin
  const BASE = 250, UNIT = 21;          // baseline y, pixels per height unit
  const VBW = 640, VBH = 322;
  const barX = (i) => X0 + i * PITCH;                 // bar left edge
  const cx = (i) => X0 + i * PITCH + BW / 2;          // bar center
  const barTop = (i) => BASE - H[i] * UNIT;

  const HVAL = 'font:600 16px ui-monospace,monospace';
  const IDX = 'font:11px ui-monospace,monospace;fill:var(--muted)';
  const PTR = 'font:700 15px ui-monospace,monospace';
  const BADGE = 'font:700 18px ui-monospace,monospace';
  const TAG = 'font:600 11px ui-monospace,monospace';
  const LEG = 'font:11px ui-monospace,monospace;fill:var(--muted)';

  function moveCaption(moved, cap, shortSide, meets) {
    const tail = meets ? ' Now l and r meet.' : '';
    if (shortSide === 'equal') {
      return 'The walls tie, either move is safe, so just move ' + moved + ' inward.' + tail;
    }
    return 'The short wall is ' + cap + ', and this is the widest pool it will ever sit in. Any narrower pool caps no higher, so it can only shrink. Drop it, move ' + moved + ' inward.' + tail;
  }

  // run the real algorithm, one snapshot per step. The measure step
  // folds min, area, and best-update onto the area line it draws.
  function buildStates() {
    const states = [];
    let left = 0, right = N - 1;
    let best = 0, bestL = null, bestR = null, bestCap = null;
    const push = (o) => states.push(Object.assign({ left, right, best, bestL, bestR, bestCap }, o));

    push({ left: 0, right: undefined, phase: 'init', line: 4,
      caption: 'Pointer l starts at index 0, the leftmost wall.' });
    push({ left: 0, right: N - 1, phase: 'init', line: 5,
      caption: 'Pointer r starts at index ' + (N - 1) + ', the rightmost wall. This is the widest pool we will ever consider.' });
    push({ phase: 'init', line: 6,
      caption: 'The best area starts at 0. Nothing measured yet.' });

    while (left < right) {
      const hl = H[left], hr = H[right];
      const cap = Math.min(hl, hr);
      const width = right - left;
      const area = cap * width;
      const shortSide = hl < hr ? 'left' : hl > hr ? 'right' : 'equal';
      const improved = area > best;
      if (improved) { best = area; bestL = left; bestR = right; bestCap = cap; }
      push({ phase: 'measure', line: 9, cap, width, area, shortSide, improved,
        caption: 'Walls ' + hl + ' and ' + hr + '. ' +
          (shortSide === 'equal' ? 'The walls tie at ' + cap + ', so either caps the water'
                                 : 'The shorter wall, height ' + cap + ', caps the water') +
          '. Width ' + width + ', area = ' + cap + ' x ' + width + ' = ' + area + '.' +
          (improved ? ' A new best.' : ' Still under ' + best + '.') });

      if (hl < hr) {
        const dropped = left; left += 1; const meets = left >= right;
        push({ phase: 'move', line: 11, dropped, moved: 'l', shortSide, cap,
          caption: moveCaption('l', cap, shortSide, meets) });
      } else {
        const dropped = right; right -= 1; const meets = left >= right;
        push({ phase: 'move', line: 12, dropped, moved: 'r', shortSide, cap,
          caption: moveCaption('r', cap, shortSide, meets) });
      }
    }

    push({ phase: 'end', line: 7,
      caption: 'Pointers l and r have met, the pool has zero width. The loop stops.' });
    push({ phase: 'return', line: 14,
      caption: 'Return best = ' + best + ', the pool held by wall ' + H[bestL] + ' at index ' + bestL + ' and wall ' + H[bestR] + ' at index ' + bestR + '.' });
    return states;
  }

  function render(s) {
    const kids = [];
    const left = s.left, right = s.right, phase = s.phase;
    const started = left != null && right != null;

    // legend, top-left
    kids.push(svg('rect', { x: 12, y: 11, width: 16, height: 12,
      style: 'fill:color-mix(in srgb, var(--accent) 20%, transparent);stroke:var(--accent);stroke-width:1' }));
    kids.push(svg('text', { x: 33, y: 21, style: LEG }, 'pool'));
    kids.push(svg('line', { x1: 74, y1: 17, x2: 92, y2: 17,
      style: 'stroke:var(--ok);stroke-width:2;stroke-dasharray:5 4' }));
    kids.push(svg('text', { x: 96, y: 21, style: LEG }, 'best'));
    kids.push(svg('rect', { x: 138, y: 11, width: 16, height: 12,
      style: 'fill:none;stroke:var(--accent);stroke-width:2' }));
    kids.push(svg('text', { x: 159, y: 21, style: LEG }, 'short wall'));

    // baseline
    kids.push(svg('line', { x1: X0 - 10, y1: BASE, x2: VBW - 16, y2: BASE,
      style: 'stroke:var(--line);stroke-width:1.5' }));

    // bars
    H.forEach((hv, i) => {
      const isLeft = i === left, isRight = i === right;
      const isActive = isLeft || isRight;
      const inWin = started && i >= left && i <= right;
      const dimmed = started && !inWin;
      const isShort = phase === 'measure' &&
        ((s.shortSide === 'left' && isLeft) || (s.shortSide === 'right' && isRight) || (s.shortSide === 'equal' && isActive));
      let fill, stroke, sw, op;
      if (isActive) {
        if (isShort) { fill = 'color-mix(in srgb, var(--accent) 22%, var(--panel))'; stroke = 'var(--accent)'; sw = 2.5; }
        else { fill = 'var(--panel)'; stroke = 'var(--ok)'; sw = 2.5; }
        op = 1;
      } else if (dimmed) {
        fill = 'var(--line)'; stroke = 'var(--line)'; sw = 1; op = 0.45;
      } else {
        fill = 'var(--panel)'; stroke = 'var(--line)'; sw = 1; op = 1;
      }
      kids.push(svg('rect', { x: barX(i), y: barTop(i), width: BW, height: H[i] * UNIT, rx: 4,
        style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw + ';opacity:' + op }));
      kids.push(svg('text', { x: cx(i), y: barTop(i) - 6, 'text-anchor': 'middle',
        style: HVAL + ';fill:' + (isActive ? 'var(--ink)' : 'var(--muted)') }, hv));
      kids.push(svg('text', { x: cx(i), y: BASE + 16, 'text-anchor': 'middle', style: IDX }, i));
    });

    // current pool water (measure) or the winning pool (return)
    if (phase === 'measure') {
      const wy = BASE - s.cap * UNIT;
      kids.push(svg('rect', { x: cx(left), y: wy, width: cx(right) - cx(left), height: s.cap * UNIT,
        style: 'fill:color-mix(in srgb, var(--accent) 20%, transparent)' }));
      kids.push(svg('line', { x1: cx(left), y1: wy, x2: cx(right), y2: wy,
        style: 'stroke:var(--accent);stroke-width:1.5;stroke-dasharray:4 3' }));
      kids.push(svg('text', { x: (cx(left) + cx(right)) / 2, y: BASE - 8, 'text-anchor': 'middle',
        style: TAG + ';fill:var(--accent)' }, 'width ' + s.width));
    } else if (phase === 'return' && s.bestL != null) {
      const wy = BASE - s.bestCap * UNIT;
      kids.push(svg('rect', { x: cx(s.bestL), y: wy, width: cx(s.bestR) - cx(s.bestL), height: s.bestCap * UNIT,
        style: 'fill:color-mix(in srgb, var(--ok) 20%, transparent)' }));
    }

    // best pool outline, dashed ok, persists once recorded
    if (s.bestL != null) {
      const by = BASE - s.bestCap * UNIT;
      kids.push(svg('rect', { x: cx(s.bestL), y: by, width: cx(s.bestR) - cx(s.bestL), height: s.bestCap * UNIT,
        style: 'fill:none;stroke:var(--ok);stroke-width:2;stroke-dasharray:5 4' }));
      kids.push(svg('text', { x: cx(s.bestL) + 4, y: by - 6, style: TAG + ';fill:var(--ok)' }, 'best ' + s.best));
    }

    // area badge, top center
    if (phase === 'measure') {
      const col = s.improved ? 'var(--accent)' : 'var(--muted)';
      kids.push(svg('text', { x: VBW / 2, y: 30, 'text-anchor': 'middle', style: BADGE + ';fill:' + col },
        'area = ' + s.cap + ' x ' + s.width + ' = ' + s.area));
    } else if (phase === 'return') {
      kids.push(svg('text', { x: VBW / 2, y: 30, 'text-anchor': 'middle', style: BADGE + ';fill:var(--ok)' },
        'best = ' + s.best));
    }

    // dropped-wall marker, move state
    if (phase === 'move' && s.dropped != null) {
      kids.push(svg('text', { x: cx(s.dropped), y: barTop(s.dropped) - 20, 'text-anchor': 'middle',
        style: TAG + ';fill:var(--muted)' }, 'drop'));
    }

    // pointers l / r under the index labels, pointing up
    const drawPtr = (label, idx, dx) => {
      if (idx == null) return;
      const px = cx(idx) + dx, tip = BASE + 24, base = BASE + 33, lab = BASE + 50;
      kids.push(svg('polygon', { points: px + ',' + tip + ' ' + (px - 5) + ',' + base + ' ' + (px + 5) + ',' + base,
        style: 'fill:var(--ink)' }));
      kids.push(svg('line', { x1: px, y1: base, x2: px, y2: base + 6, style: 'stroke:var(--ink);stroke-width:1.5' }));
      kids.push(svg('text', { x: px, y: lab, 'text-anchor': 'middle', style: PTR + ';fill:var(--ink)' }, label));
    };
    if (phase !== 'return') {
      drawPtr('l', left, -7);
      drawPtr('r', right, 7);
    }

    return svg('svg', { viewBox: '0 0 ' + VBW + ' ' + VBH, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
