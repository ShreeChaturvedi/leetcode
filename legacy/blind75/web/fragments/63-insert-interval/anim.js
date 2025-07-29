'use strict';

// Insert [4,8] into [[1,2],[3,5],[6,7],[8,10],[12,16]]. Three phases on a shared
// number line: copy the intervals left of the new one, absorb every overlapper as
// the new band grows (min start, max end), push it once, copy the tail. The band
// swallowing bars and the bars recoloring by role is the lesson.
registerAnim('p63-insert', (ctx) => {
  const INTERVALS = [[1, 2], [3, 5], [6, 7], [8, 10], [12, 16]];
  const X0 = 34, UX = 38;                  // number line: value v -> x
  const xv = (v) => X0 + v * UX;
  const BAND_T = 50, BAND_B = 100;         // growing new-interval band, behind bars
  const BAR_T = 56, BAR_H = 38;            // input interval bars
  const AXIS_Y = 114;

  const LEG = 'font:11px ui-monospace,monospace';
  const TICK = 'font:11px ui-monospace,monospace';
  const NEWLBL = 'font:600 13px ui-monospace,monospace';
  const IVLBL = 'font:600 16px ui-monospace,monospace';

  // run the real three-phase algorithm, one snapshot per line executed
  function buildStates() {
    const S = [];
    const status = ['pending', 'pending', 'pending', 'pending', 'pending'];
    const iv = [4, 8];
    let merged = false;
    const snap = (line, cur, caption) =>
      S.push({ line, cur, caption, newIv: iv.slice(), status: status.slice(), merged });

    snap(4, null, 'start with an empty output. the new interval [4,8] drops onto the line, ready to insert.');
    snap(5, 0, 'i walks the intervals left to right, sorted by start with no overlaps.');

    // phase 1: copy intervals ending before the new start (4)
    snap(7, 0, 'phase 1: [1,2] ends at 2, before the new start 4. no overlap, it stays as is.');
    status[0] = 'kept';
    snap(8, 0, 'copy [1,2] straight into the output, untouched.');
    snap(9, 1, 'advance i to [3,5].');
    snap(7, 1, '[3,5] ends at 5, not before 4. phase 1 stops, the overlap region begins here.');

    // phase 2: absorb every overlapper by widening the new interval
    snap(12, 1, 'phase 2: [3,5] starts at 3, at or before the new end 8. it overlaps.');
    iv[0] = Math.min(iv[0], 3);
    snap(13, 1, 'pull the new start down to min(4,3) = 3.');
    iv[1] = Math.max(iv[1], 5);
    status[1] = 'absorbed';
    snap(14, 1, 'new end is max(8,5) = 8, unchanged. [3,5] is absorbed into the new interval.');
    snap(15, 2, 'advance i to [6,7].');

    snap(12, 2, '[6,7] starts at 6, inside the new interval. it overlaps too.');
    iv[0] = Math.min(iv[0], 6);
    snap(13, 2, 'new start stays min(3,6) = 3.');
    iv[1] = Math.max(iv[1], 7);
    status[2] = 'absorbed';
    snap(14, 2, 'new end stays max(8,7) = 8. [6,7] sits fully inside, absorbed with no growth.');
    snap(15, 3, 'advance i to [8,10].');

    snap(12, 3, '[8,10] starts at 8, exactly the new end. touching counts, so the test is <= not <.');
    iv[0] = Math.min(iv[0], 8);
    snap(13, 3, 'new start stays min(3,8) = 3.');
    iv[1] = Math.max(iv[1], 10);
    status[3] = 'absorbed';
    snap(14, 3, 'new end grows to max(8,10) = 10, swallowing [8,10]. the interval is now [3,10].');
    snap(15, 4, 'advance i to [12,16].');

    snap(12, 4, '[12,16] starts at 12, past the new end 10. no overlap, phase 2 ends.');

    merged = true;
    snap(17, null, 'push the merged interval [3,10] into the output exactly once, its span is final.');

    // phase 3: copy the untouched tail
    snap(19, 4, 'phase 3: intervals remain, copy the untouched tail.');
    status[4] = 'kept';
    snap(20, 4, 'copy [12,16] as is. it starts after [3,10], so it is left alone.');
    snap(23, null, 'return [[1,2],[3,10],[12,16]], sorted and overlap-free.');

    return S;
  }

  function render(s) {
    const W = 700, H = 148;
    const kids = [];

    // legend: role colors offloaded from the caption
    const legend = [[34, 'current', 'var(--accent)'], [206, 'kept / merged', 'var(--ok)'], [376, 'absorbed', 'var(--bad)']];
    legend.forEach(([lx, txt, col]) => {
      kids.push(svg('rect', { x: lx, y: 8, width: 14, height: 10, rx: 2, style: 'fill:' + col + ';fill-opacity:0.85' }));
      kids.push(svg('text', { x: lx + 20, y: 17, style: LEG + ';fill:var(--muted)' }, txt));
    });

    // number line with integer ticks and labels
    kids.push(svg('line', { x1: xv(0), y1: AXIS_Y, x2: xv(16), y2: AXIS_Y, style: 'stroke:var(--line);stroke-width:1.5' }));
    for (let v = 0; v <= 16; ++v) {
      kids.push(svg('line', { x1: xv(v), y1: AXIS_Y - 3, x2: xv(v), y2: AXIS_Y + 3, style: 'stroke:var(--line);stroke-width:1' }));
      kids.push(svg('text', { x: xv(v), y: AXIS_Y + 18, 'text-anchor': 'middle', style: TICK + ';fill:var(--muted)' }, v));
    }

    // the new interval as a band behind the bars, widening as it absorbs
    const a = s.newIv[0], b = s.newIv[1];
    const bandCol = s.merged ? 'var(--ok)' : 'var(--accent)';
    kids.push(svg('rect', { x: xv(a), y: BAND_T, width: xv(b) - xv(a), height: BAND_B - BAND_T, rx: 7,
      style: 'fill:' + bandCol + ';fill-opacity:0.13;stroke:' + bandCol + ';stroke-width:2' + (s.merged ? '' : ';stroke-dasharray:6 4') }));
    kids.push(svg('text', { x: (xv(a) + xv(b)) / 2, y: BAND_T - 8, 'text-anchor': 'middle',
      style: NEWLBL + ';fill:' + bandCol }, (s.merged ? 'merged [' : 'new [') + a + ',' + b + ']'));

    // input interval bars, colored by role
    INTERVALS.forEach((iv, idx) => {
      const st = s.status[idx];
      let stroke = 'var(--muted)', fill = 'var(--panel)';
      if (st === 'kept') { stroke = 'var(--ok)'; fill = 'color-mix(in srgb, var(--ok) 14%, var(--panel))'; }
      else if (st === 'absorbed') { stroke = 'var(--bad)'; fill = 'color-mix(in srgb, var(--bad) 16%, var(--panel))'; }
      const x1 = xv(iv[0]), w = xv(iv[1]) - xv(iv[0]);
      kids.push(svg('rect', { x: x1, y: BAR_T, width: w, height: BAR_H, rx: 6,
        style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:1.5' }));
      kids.push(svg('text', { x: x1 + w / 2, y: BAR_T + BAR_H / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: IVLBL + ';fill:var(--ink)' }, iv[0] + ',' + iv[1]));
      // focus ring on the interval under consideration, keeps its role color visible
      if (s.cur === idx) {
        kids.push(svg('rect', { x: x1 - 3, y: BAR_T - 3, width: w + 6, height: BAR_H + 6, rx: 8,
          style: 'fill:none;stroke:var(--accent);stroke-width:2.5' }));
      }
    });

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
