'use strict';

// Rolling two-way DP for Decode Ways. Digits sit on top, the ways(k) cells below.
// Computing ways(i+1) fires two branches into it: a short one-digit arc from ways(i)
// when s[i] is nonzero, and a long two-digit arc from ways(i-1) when s[i-1..i] is 10..26.
// prev2 / prev1 / cur slide one cell right each iteration. That slide, plus which branch
// lives or dies, is the whole lesson. Try "06" to watch both branches go dead.
registerAnim('p54-decode', (ctx) => {
  const W = 680, H = 252;

  const okTint = 'color-mix(in srgb, var(--ok) 15%, transparent)';
  const badTint = 'color-mix(in srgb, var(--bad) 14%, transparent)';
  const accTint = 'color-mix(in srgb, var(--accent) 13%, transparent)';
  const warnTint = 'color-mix(in srgb, var(--warn) 15%, transparent)';

  const LBL = 'font:11px ui-monospace,monospace';
  const IDX = 'font:italic 10px ui-monospace,monospace';
  const DIG = 'font:600 20px ui-monospace,monospace';
  const VAL = 'font:600 18px ui-monospace,monospace';
  const PTR = 'font:700 11px ui-monospace,monospace';
  const ARCL = 'font:700 10px ui-monospace,monospace';
  const FORM = 'font:13px ui-monospace,monospace';

  const digTop = 40, digH = 40;         // digit boxes 40..80
  const dpTop = 148, dpH = 42;          // ways cells 148..190

  // ---- run the real algorithm, one snapshot per executed line ----
  function buildStates(s) {
    const n = s.length;
    const dp = new Array(n + 1).fill(null);
    const states = [];
    const base = () => ({
      s, n, dp: dp.slice(), i: null, p2: null, p1: null, cu: null,
      prev2Val: null, prev1Val: null, curVal: null,
      oneOK: null, twoOK: null, twoVal: null, phase: '', formula: ''
    });
    const push = (o) => states.push(Object.assign(base(), o));

    push({ line: 3, phase: 'guard', formula: 's is not empty, continue',
      caption: 's = "' + s + '" is not empty, so the guard passes and we set up the two seeds.' });

    dp[0] = 1;
    push({ line: 4, phase: 'seed2', dp: dp.slice(), p2: 0, prev2Val: 1, formula: 'ways(0) = 1',
      caption: 'prev2 = 1 for the empty prefix, one way to decode nothing. this seed is what every decoding multiplies through. drop it to 0 and the whole answer collapses.' });

    const first = s[0] !== '0' ? 1 : 0;
    dp[1] = first;
    push({ line: 5, phase: 'seed1', dp: dp.slice(), p2: 0, p1: 1, prev2Val: 1, prev1Val: first,
      formula: 'ways(1) = ' + first,
      caption: s[0] !== '0'
        ? "prev1 = 1, the first digit '" + s[0] + "' decodes one way on its own."
        : "prev1 = 0, the first digit is '0'. a lone zero maps to no letter, so this one-digit prefix decodes zero ways." });

    let prev2 = 1, prev1 = first;
    for (let i = 1; i < n; ++i) {
      const pair = s[i - 1] + s[i];
      push({ line: 6, phase: 'loop', dp: dp.slice(), i, p2: i - 1, p1: i, prev2Val: prev2, prev1Val: prev1,
        formula: 'i = ' + i + ', in range',
        caption: "i = " + i + ", still in range. we compute ways(" + (i + 1) + ") for the prefix ending at digit '" + s[i] + "'." });

      let cur = 0;
      push({ line: 7, phase: 'cur0', dp: dp.slice(), i, p2: i - 1, p1: i, cu: i + 1, prev2Val: prev2, prev1Val: prev1, curVal: 0,
        formula: 'ways(' + (i + 1) + ') = 0',
        caption: 'cur = 0, the tally for ways(' + (i + 1) + '). the two branches add into it.' });

      const oneOK = s[i] !== '0';
      if (oneOK) cur += prev1;
      push({ line: 8, phase: 'one', dp: dp.slice(), i, p2: i - 1, p1: i, cu: i + 1, prev2Val: prev2, prev1Val: prev1, curVal: cur, oneOK,
        formula: 'ways(' + (i + 1) + ') = ' + cur + (oneOK ? '   (+ prev1)' : '   (one-digit dead)'),
        caption: oneOK
          ? "digit '" + s[i] + "' is nonzero, so it stands alone as " + s[i] + ". add prev1 = " + prev1 + ", cur = " + cur + "."
          : "digit '0' has no single-letter code, so the one-digit branch is dead. cur stays " + cur + "." });

      const twoVal = (+s[i - 1]) * 10 + (+s[i]);
      push({ line: 9, phase: 'twoval', dp: dp.slice(), i, p2: i - 1, p1: i, cu: i + 1, prev2Val: prev2, prev1Val: prev1, curVal: cur, oneOK, twoVal,
        formula: "'" + pair + "' reads as " + twoVal,
        caption: "read the last two digits '" + pair + "' as the number " + twoVal + "." });

      const twoOK = twoVal >= 10 && twoVal <= 26;
      if (twoOK) cur += prev2;
      push({ line: 10, phase: 'two', dp: dp.slice(), i, p2: i - 1, p1: i, cu: i + 1, prev2Val: prev2, prev1Val: prev1, curVal: cur, oneOK, twoOK, twoVal,
        formula: 'ways(' + (i + 1) + ') = ' + cur + (twoOK ? '   (+ prev2)' : '   (two-digit dead)'),
        caption: twoOK
          ? twoVal + " is between 10 and 26, a real letter, so add prev2 = " + prev2 + ", cur = " + cur + "."
          : (twoVal < 10
              ? twoVal + " is below 10, a leading zero, so '" + pair + "' has no two-digit letter. that branch is dead, cur = " + cur + "."
              : twoVal + " is above 26, past Z, so '" + pair + "' has no two-digit letter. that branch is dead, cur = " + cur + ".") });

      dp[i + 1] = cur;
      push({ line: 11, phase: 'slide2', dp: dp.slice(), i, p2: i, p1: i, cu: i + 1, prev2Val: prev2, prev1Val: prev1, curVal: cur, oneOK, twoOK, twoVal,
        formula: 'prev2 = prev1 = ' + prev1,
        caption: 'prev2 = prev1, the pair slides one cell to the right.' });
      prev2 = prev1;

      push({ line: 12, phase: 'slide1', dp: dp.slice(), i, p2: i, p1: i + 1, prev2Val: prev2, prev1Val: cur, curVal: cur,
        formula: 'ways(' + (i + 1) + ') = ' + cur + ', settled',
        caption: 'prev1 = cur = ' + cur + '. ways(' + (i + 1) + ') is settled at ' + cur + '.' });
      prev1 = cur;
    }

    push({ line: 6, phase: 'exit', dp: dp.slice(), i: n, p2: n - 1, p1: n, prev2Val: prev2, prev1Val: prev1,
      formula: 'i = ' + n + ' = length, stop',
      caption: 'i reaches ' + n + ', the string length, so the loop condition fails and the walk ends.' });

    push({ line: 14, phase: 'return', dp: dp.slice(), p1: n, prev1Val: prev1, formula: 'ways("' + s + '") = ' + prev1,
      caption: 'return prev1 = ' + prev1 + '. ' + (prev1 === 0
        ? '"' + s + '" cannot be decoded, 0 ways.'
        : '"' + s + '" decodes in ' + prev1 + (prev1 === 1 ? ' way.' : ' ways.')) });

    return states;
  }

  // ---- pure repaint from one state ----
  function render(s) {
    const n = s.n;
    const kids = [];
    const DX = Math.min(150, Math.floor((W - 90) / Math.max(1, n)));
    const spanW = n * DX;
    const x0 = (W - spanW) / 2;                 // center x of ways cell 0
    const dpX = (k) => x0 + k * DX;
    const digX = (j) => x0 + (j + 0.5) * DX;
    const CW = Math.min(46, DX - 10);
    const DW = Math.min(40, DX - 16);

    const showOne = ['one', 'twoval', 'two', 'slide2'].includes(s.phase);
    const showTwo = ['twoval', 'two', 'slide2'].includes(s.phase);
    const oneKnown = ['one', 'twoval', 'two', 'slide2'].includes(s.phase);
    const twoKnown = ['two', 'slide2'].includes(s.phase);

    // legend: the three rolling roles
    const leg = [['prev2 = ways(i-1)', 'var(--ok)'], ['prev1 = ways(i)', 'var(--accent)'], ['cur = ways(i+1)', 'var(--warn)']];
    let lx = 12;
    leg.forEach(([t, col]) => {
      kids.push(svg('rect', { x: lx, y: 8, width: 12, height: 12, rx: 3, style: 'fill:none;stroke:' + col + ';stroke-width:2' }));
      kids.push(svg('text', { x: lx + 17, y: 18, style: LBL + ';fill:var(--muted)' }, t));
      lx += 17 + t.length * 6.3 + 16;
    });

    // ---- digit boxes ----
    for (let j = 0; j < n; ++j) {
      let fill = 'var(--panel)', stroke = 'var(--line)', sw = 1;
      const isCurDig = s.i != null && j === s.i && !['exit', 'return'].includes(s.phase);
      if (isCurDig) {
        stroke = 'var(--accent)'; sw = 2;
        if (oneKnown) { stroke = s.oneOK ? 'var(--ok)' : 'var(--bad)'; fill = s.oneOK ? okTint : badTint; }
      }
      if (showTwo && s.i != null && j === s.i - 1) {   // left half of the pair
        stroke = s.phase === 'twoval' ? 'var(--muted)' : (twoKnown && s.twoOK) ? 'var(--ok)' : 'var(--bad)';
        sw = 2;
      }
      kids.push(svg('rect', { x: digX(j) - DW / 2, y: digTop, width: DW, height: digH, rx: 7,
        style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
      kids.push(svg('text', { x: digX(j), y: digTop + digH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: DIG + ';fill:var(--ink)' }, s.s[j]));
      kids.push(svg('text', { x: digX(j), y: digTop - 6, 'text-anchor': 'middle', style: IDX + ';fill:var(--muted)' }, 's[' + j + ']'));
    }

    // ---- branch arcs, drawn in the gap above the ways cells ----
    const arc = (xa, xb, lift, col, dashed, label) => {
      const midx = (xa + xb) / 2, topy = dpTop - lift;
      kids.push(svg('path', { d: 'M ' + xa + ' ' + dpTop + ' Q ' + midx + ' ' + topy + ' ' + xb + ' ' + dpTop,
        style: 'fill:none;stroke:' + col + ';stroke-width:2' + (dashed ? ';stroke-dasharray:4 3' : '') }));
      kids.push(svg('polygon', { points: xb + ',' + (dpTop + 1) + ' ' + (xb - 4) + ',' + (dpTop - 7) + ' ' + (xb + 4) + ',' + (dpTop - 7),
        style: 'fill:' + col }));
      kids.push(svg('text', { x: midx, y: topy - 3, 'text-anchor': 'middle', style: ARCL + ';fill:' + col }, label));
    };
    if (showTwo && s.i != null) {
      const col = s.phase === 'twoval' ? 'var(--muted)' : s.twoOK ? 'var(--ok)' : 'var(--bad)';
      const label = s.phase === 'twoval' ? '2 digits?' : s.twoOK ? '+' + s.prev2Val : 'dead';
      arc(dpX(s.i - 1) + 5, dpX(s.i + 1) - 7, 52, col, s.phase !== 'twoval' && !s.twoOK, label);
    }
    if (showOne && s.i != null) {
      const col = s.oneOK ? 'var(--ok)' : 'var(--bad)';
      const label = s.oneOK ? '+' + s.prev1Val : 'dead';
      arc(dpX(s.i) + 5, dpX(s.i + 1) + 5, 26, col, !s.oneOK, label);
    }

    // ---- ways cells ----
    for (let k = 0; k <= n; ++k) {
      const filled = s.dp[k] != null;
      const isCur = k === s.cu;
      const isP1 = k === s.p1;
      const isP2 = k === s.p2;
      const isAns = s.phase === 'return' && k === n;
      let stroke = 'var(--line)', fill = 'var(--panel)', tcol = 'var(--ink)', sw = 1;
      if (isAns) { stroke = 'var(--ok)'; fill = okTint; tcol = 'var(--ok)'; sw = 2.6; }
      else if (isCur) { stroke = 'var(--warn)'; fill = warnTint; tcol = 'var(--warn)'; sw = 2.4; }
      else if (isP1) { stroke = 'var(--accent)'; fill = accTint; sw = 2.2; }
      else if (isP2) { stroke = 'var(--ok)'; sw = 2.2; }
      kids.push(svg('rect', { x: dpX(k) - CW / 2, y: dpTop, width: CW, height: dpH, rx: 7,
        style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
      let val = null;
      if (filled) val = s.dp[k];
      else if (isCur && s.curVal != null) val = s.curVal;
      if (val != null) {
        kids.push(svg('text', { x: dpX(k), y: dpTop + dpH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central',
          style: VAL + ';fill:' + tcol }, val));
      }
      kids.push(svg('text', { x: dpX(k), y: dpTop - 6, 'text-anchor': 'middle', style: IDX + ';fill:var(--muted)' }, k));
    }

    // ---- prev2 / prev1 / cur arrows below the ways cells ----
    const py = dpTop + dpH;
    const drawPtr = (k, label, col, off) => {
      if (k == null) return;
      const px = dpX(k) + off;
      kids.push(svg('polygon', { points: px + ',' + (py + 5) + ' ' + (px - 5) + ',' + (py + 13) + ' ' + (px + 5) + ',' + (py + 13), style: 'fill:' + col }));
      kids.push(svg('line', { x1: px, y1: py + 13, x2: px, y2: py + 21, style: 'stroke:' + col + ';stroke-width:1.6' }));
      kids.push(svg('text', { x: px, y: py + 33, 'text-anchor': 'middle', style: PTR + ';fill:' + col }, label));
    };
    if (s.phase === 'return') {
      kids.push(svg('text', { x: dpX(n), y: py + 20, 'text-anchor': 'middle', style: PTR + ';fill:var(--ok)' }, 'answer'));
    } else {
      const same21 = s.p2 != null && s.p2 === s.p1;
      drawPtr(s.p2, 'prev2', 'var(--ok)', same21 ? -13 : 0);
      drawPtr(s.p1, 'prev1', 'var(--accent)', same21 ? 13 : 0);
      drawPtr(s.cu, 'cur', 'var(--warn)', 0);
    }

    // ---- running formula along the bottom ----
    const fcol = s.phase === 'return' ? 'var(--ok)' : 'var(--muted)';
    kids.push(svg('text', { x: W / 2, y: H - 12, 'text-anchor': 'middle', style: FORM + ';fill:' + fcol }, s.formula));

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  // ---- play-with-it: type a string or pick a preset ----
  const input = h('input', { class: 'mini', type: 'text', value: '226', maxlength: 8, 'aria-label': 'digit string', style: 'width:84px' });
  const runInput = () => {
    let v = (input.value || '').replace(/\D/g, '').slice(0, 8);
    if (v === '') v = '0';
    input.value = v;
    ctx.reset(buildStates(v));
  };
  input.addEventListener('change', runInput);
  input.addEventListener('keydown', (e) => { if (e.key === 'Enter') runInput(); });
  const preset = (label) => {
    const b = h('button', { class: 'mini', type: 'button' }, label);
    b.addEventListener('click', () => { input.value = label; runInput(); });
    return b;
  };
  const controls = h('div', { style: 'display:flex;gap:6px;align-items:center;flex-wrap:wrap' },
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 'decode:'),
    input, preset('226'), preset('06'), preset('1226'), preset('10'));

  return { states: buildStates('226'), render, controls };
});
