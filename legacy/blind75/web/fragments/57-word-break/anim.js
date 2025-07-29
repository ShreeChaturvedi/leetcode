'use strict';

// Word break as reachable cut points. s = "leetcode", dict {"leet","code"}.
// A rail of cut points 0..n sits above the characters. A cut lights up --ok when
// reachable, and each confirmed reach is a lower --ok arc from its source cut,
// labeled with the matched word. The current probe is a higher arc, --accent when
// the slice hits the dict, dashed --muted when it misses. Dead cuts stay dim.
registerAnim('p57-break', (ctx) => {
  const S = 'leetcode';
  const CH = [...S];                 // characters, index 0..7
  const N = S.length;                // 8, cut points run 0..N

  const A0 = { from: 0, to: 4, word: 'leet' };   // first confirmed segment
  const A1 = { from: 4, to: 8, word: 'code' };   // second confirmed segment

  // reachable-cut arrays are post-state snapshots. r[k] = cut k reachable.
  const T = true, F = false;
  const seed = [T, F, F, F, F, F, F, F, F];
  const r4 = [T, F, F, F, T, F, F, F, F];
  const r8 = [T, F, F, F, T, F, F, F, T];

  const states = [
    { line: 6, r: seed, i: null, j: null, word: null, match: false, arcs: [], phase: 'seed',
      caption: "seed dp[0] = true. the empty prefix before the string is reachable by definition, every split grows from this anchor." },
    { line: 9, r: seed, i: 1, j: 0, word: 'l', match: false, arcs: [], phase: 'scan',
      caption: "i = 1, prefix 'l'. cut 0 is reachable, so test s[0,1) = 'l'. not in the dict, so cut 1 stays dead." },
    { line: 8, r: seed, i: 3, j: null, word: null, match: false, arcs: [], phase: 'dead',
      caption: "'le' and 'lee' fail the same way. when j lands on a dead cut, dp[j] short-circuits false and no slice is even built. cuts 1 to 3 unreachable." },
    { line: 9, r: seed, i: 4, j: 0, word: 'leet', match: true, arcs: [], phase: 'scan',
      caption: "i = 4, prefix 'leet'. from reachable cut 0, test s[0,4) = 'leet'. it is in the dict." },
    { line: 10, r: r4, i: 4, j: 0, word: 'leet', match: true, arcs: [A0], phase: 'match',
      caption: "so dp[4] = true and break ends the j scan. cut 4 is reachable now, 'leet' locked in as the first word." },
    { line: 9, r: r4, i: 5, j: 0, word: 'leetc', match: false, arcs: [A0], phase: 'scan',
      caption: "i = 5. from cut 0, s[0,5) = 'leetc' is not a word." },
    { line: 9, r: r4, i: 5, j: 4, word: 'c', match: false, arcs: [A0], phase: 'scan',
      caption: "cuts 1 to 3 are dead and skipped. from reachable cut 4, s[4,5) = 'c' is not a word either, so cut 5 stays dead." },
    { line: 8, r: r4, i: 7, j: null, word: null, match: false, arcs: [A0], phase: 'dead',
      caption: "cuts 6 and 7 fall the same way. the only launch points are cuts 0 and 4, and no dict word ends at 5, 6, or 7." },
    { line: 9, r: r4, i: 8, j: 0, word: 'leetcode', match: false, arcs: [A0], phase: 'scan',
      caption: "i = 8, the final cut. from cut 0, the whole 'leetcode' is not one dict word." },
    { line: 9, r: r4, i: 8, j: 4, word: 'code', match: true, arcs: [A0], phase: 'scan',
      caption: "from reachable cut 4, test s[4,8) = 'code'. it is in the dict." },
    { line: 10, r: r8, i: 8, j: 4, word: 'code', match: true, arcs: [A0, A1], phase: 'match',
      caption: "dp[8] = true. the cut at the end of the string is reachable, so 'leet' then 'code' covers the whole word." },
    { line: 15, r: r8, i: null, j: null, word: null, match: false, arcs: [A0, A1], phase: 'return', done: true,
      caption: "return dp[8] = true. 'leetcode' splits into 'leet' + 'code'." },
  ];

  const W = 640, H = 224;
  const X0 = 64, CW = 54, GAP = 8, PITCH = CW + GAP;   // 62
  const cellX = (k) => X0 + k * PITCH;
  const cellCtr = (k) => cellX(k) + CW / 2;
  const cutX = (k) => X0 + k * PITCH - GAP / 2;         // cut k sits in the gap before cell k
  const BOXY = 114, BOXH = 48;
  const RAILY = 94, RAD = 11;
  const ANCHOR = RAILY - RAD;                           // arc endpoints hug the top of each cut
  const APEX_CONF = 62, APEX_PROBE = 40;
  const FORMY = 210;

  const LEG = 'font:11px ui-monospace,monospace';
  const CUT = 'font:600 12px ui-monospace,monospace';
  const LETTER = 'font:600 20px ui-monospace,monospace';
  const ARC = 'font:700 12px ui-monospace,monospace';
  const FORM = 'font:13px ui-monospace,monospace';

  function statusText(s) {
    if (s.phase === 'seed') return 'dp[0] = true';
    if (s.phase === 'return') return 'dp[' + N + '] = true  ->  return true';
    if (s.phase === 'dead') return 'no dict word from a reachable cut, dp stays false here';
    if (s.phase === 'match') return 'dp[' + s.i + '] = true';
    if (s.phase === 'scan') return 's[' + s.j + ',' + s.i + ') = "' + s.word + '"  ' + (s.match ? 'in dict' : 'not in dict');
    return '';
  }

  function arc(kids, from, to, apex, col, dashed, word) {
    const x1 = cutX(from), x2 = cutX(to), mid = (x1 + x2) / 2;
    kids.push(svg('path', { d: 'M ' + x1 + ' ' + ANCHOR + ' Q ' + mid + ' ' + apex + ' ' + x2 + ' ' + ANCHOR,
      style: 'fill:none;stroke:' + col + ';stroke-width:2' + (dashed ? ';stroke-dasharray:4 3' : '') }));
    kids.push(svg('polygon', { points: x2 + ',' + ANCHOR + ' ' + (x2 - 5) + ',' + (ANCHOR - 8) + ' ' + (x2 + 5) + ',' + (ANCHOR - 8),
      style: 'fill:' + col }));
    kids.push(svg('text', { x: mid, y: apex - 4, 'text-anchor': 'middle', style: ARC + ';fill:' + col }, '"' + word + '"'));
  }

  function render(s) {
    const kids = [];
    const conf = new Set();
    s.arcs.forEach((a) => { for (let k = a.from; k < a.to; ++k) conf.add(k); });

    // legend
    const leg = [['reachable cut', 'var(--ok)'], ['testing', 'var(--accent)'], ['dead', 'var(--muted)']];
    let lx = 14;
    leg.forEach(([t, col]) => {
      kids.push(svg('circle', { cx: lx + 6, cy: 14, r: 6, style: 'fill:none;stroke:' + col + ';stroke-width:2' }));
      kids.push(svg('text', { x: lx + 17, y: 18, style: LEG + ';fill:var(--muted)' }, t));
      lx += 34 + t.length * 6.6;
    });

    // confirmed segmentation arcs, lower tier
    s.arcs.forEach((a) => arc(kids, a.from, a.to, APEX_CONF, 'var(--ok)', false, a.word));

    // current probe arc, upper tier (only while scanning a j)
    if (s.phase === 'scan') {
      arc(kids, s.j, s.i, APEX_PROBE, s.match ? 'var(--accent)' : 'var(--muted)', !s.match, s.word);
    }

    // cut points on the rail
    for (let k = 0; k <= N; ++k) {
      const reach = s.r[k], isI = s.i === k, isJ = s.j === k;
      let stroke = 'var(--line)', fill = 'var(--panel)', tcol = 'var(--muted)', sw = 1.2, dash = ';stroke-dasharray:2 2';
      if (isI) { stroke = 'var(--accent)'; fill = 'color-mix(in srgb, var(--accent) 16%, transparent)'; tcol = 'var(--accent)'; sw = 2.4; dash = ''; }
      else if (isJ) { stroke = 'var(--accent)'; tcol = 'var(--accent)'; sw = 2; dash = ';stroke-dasharray:3 2'; }
      else if (reach) { stroke = 'var(--ok)'; fill = 'color-mix(in srgb, var(--ok) 16%, transparent)'; tcol = 'var(--ok)'; sw = 2; dash = ''; }
      kids.push(svg('circle', { cx: cutX(k), cy: RAILY, r: RAD, style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw + dash }));
      kids.push(svg('text', { x: cutX(k), y: RAILY + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: CUT + ';fill:' + tcol }, k));
    }

    // character boxes
    CH.forEach((ch, k) => {
      const inProbe = s.phase === 'scan' && k >= s.j && k < s.i;
      let stroke = 'var(--line)', fill = 'var(--panel)', tcol = 'var(--ink)', sw = 1;
      if (inProbe) {
        if (s.match) { stroke = 'var(--accent)'; fill = 'color-mix(in srgb, var(--accent) 12%, transparent)'; tcol = 'var(--accent)'; sw = 2; }
        else { stroke = 'var(--muted)'; tcol = 'var(--muted)'; sw = 1.4; }
      } else if (conf.has(k)) {
        stroke = 'var(--ok)'; fill = 'color-mix(in srgb, var(--ok) 12%, transparent)'; sw = 1.6;
      }
      kids.push(svg('rect', { x: cellX(k), y: BOXY, width: CW, height: BOXH, rx: 7,
        style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
      kids.push(svg('text', { x: cellCtr(k), y: BOXY + BOXH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: LETTER + ';fill:' + tcol }, ch));
    });

    // row labels
    kids.push(svg('text', { x: 40, y: RAILY + 1, 'text-anchor': 'end', 'dominant-baseline': 'central', style: LEG + ';fill:var(--muted)' }, 'cut'));
    kids.push(svg('text', { x: 40, y: BOXY + BOXH / 2 + 1, 'text-anchor': 'end', 'dominant-baseline': 'central', style: LEG + ';fill:var(--muted)' }, 's'));

    // bottom status line
    const status = statusText(s);
    if (status) {
      const col = (s.done || s.phase === 'match') ? 'var(--ok)' : s.phase === 'dead' ? 'var(--muted)' : 'var(--ink)';
      kids.push(svg('text', { x: W / 2, y: FORMY, 'text-anchor': 'middle', style: FORM + ';fill:' + col }, status));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states, render };
});
