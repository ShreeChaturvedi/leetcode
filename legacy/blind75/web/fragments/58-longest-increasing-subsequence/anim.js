'use strict';

// ---- approach 1: O(n^2) dp over nums = [10,9,2,5,3,7,101,18]. Two strips, nums on top and
// dp below. dp[i] = 1 + the best dp[j] among earlier j with nums[j] < nums[i]. The current
// cell is --accent, its winning source is dashed, an arc carries dp[j] + 1 into dp[i], the
// guard highlights every candidate j, settled cells mute and a running best badge tracks the max.
registerAnim('p58-dp', (ctx) => {
  const NUMS = [10, 9, 2, 5, 3, 7, 101, 18];
  const N = NUMS.length;

  function buildStates() {
    const dp = new Array(N).fill(1);
    const states = [];
    const snap = (o) => states.push(Object.assign({
      dp: dp.slice(), i: null, cand: [], src: null, best: null, phase: 'guard', answerIdx: [],
    }, o));

    snap({ line: 4, phase: 'seed', dp: dp.slice(), best: 1,
      caption: 'every element alone is a length-1 run, so seed dp = 1 across the board.' });
    snap({ line: 5, phase: 'seedbest', best: 1,
      caption: 'best tracks the longest run seen so far. with one element that is 1.' });

    let best = 1;
    // authored per index. routine indices get one guard state, chain builders add a relax
    // (and a best bump when they set a new record). cand = valid predecessors, src = winner.
    const steps = [
      { i: 1, cand: [], src: null },
      { i: 2, cand: [], src: null },
      { i: 3, cand: [2], src: 2 },
      { i: 4, cand: [2], src: 2 },
      { i: 5, cand: [2, 3, 4], src: 3 },
      { i: 6, cand: [0, 1, 2, 3, 4, 5], src: 5 },
      { i: 7, cand: [0, 1, 2, 3, 4, 5], src: 5 },
    ];
    for (const st of steps) {
      const i = st.i, v = NUMS[i];
      const candStr = st.cand.map((j) => NUMS[j]).join(', ');
      snap({ line: 8, phase: 'guard', i, cand: st.cand, best,
        caption: st.cand.length
          ? v + ' at index ' + i + ': earlier values smaller than ' + v + ' are ' + candStr + '.'
          : v + ' at index ' + i + ': nothing to its left is smaller, so dp stays 1.' });
      if (st.src != null) {
        dp[i] = dp[st.src] + 1;
        snap({ line: 9, phase: 'relax', i, cand: st.cand, src: st.src, best,
          caption: 'the best chain ends at ' + NUMS[st.src] + ' (dp = ' + dp[st.src] + '), so dp[' + i + '] = dp[' + st.src + '] + 1 = ' + dp[i] + '.' });
        if (dp[i] > best) {
          best = dp[i];
          snap({ line: 12, phase: 'bestup', i, best,
            caption: 'dp[' + i + '] = ' + dp[i] + ' sets a new record, best is now ' + best + '.' });
        }
      }
    }

    const mx = Math.max.apply(null, dp);
    const answerIdx = [];
    dp.forEach((v, k) => { if (v === mx) answerIdx.push(k); });
    snap({ line: 14, phase: 'return', best: mx, answerIdx,
      caption: 'return best = ' + mx + '. two indices reach it, one such chain is 2, 5, 7, 18.' });
    return states;
  }

  const W = 720, H = 284;
  const X0 = 62, CW = 64, GAP = 9;
  const cellX = (k) => X0 + k * (CW + GAP);
  const ctr = (k) => cellX(k) + CW / 2;
  const NY = 74, NH = 40;               // nums row
  const DY = 156, DH = 46;              // dp row
  const IDX_Y = DY + DH + 17;
  const APEX_Y = 128;                   // arc apex, sits in the gap between the rows

  const LEG = 'font:11px ui-monospace,monospace';
  const VAL = 'font:600 17px ui-monospace,monospace';
  const RLBL = 'font:600 11px ui-monospace,monospace';
  const IDX = 'font:11px ui-monospace,monospace';
  const BADGE = 'font:600 12px ui-monospace,monospace';
  const ARC = 'font:700 11px ui-monospace,monospace';
  const FORM = 'font:13px ui-monospace,monospace';

  function render(s) {
    const kids = [];
    const i = s.i;
    const candSet = new Set(s.cand || []);

    // legend
    const leg = [['writing dp[i]', 'var(--accent)', false], ['source dp[j]', 'var(--accent)', true], ['nums[j] < nums[i]', 'var(--ok)', true]];
    let lx = 12;
    leg.forEach(([t, col, dashed]) => {
      kids.push(svg('rect', { x: lx, y: 8, width: 13, height: 13, rx: 3, style: 'fill:none;stroke:' + col + ';stroke-width:1.8' + (dashed ? ';stroke-dasharray:3 2' : '') }));
      kids.push(svg('text', { x: lx + 18, y: 19, style: LEG + ';fill:var(--muted)' }, t));
      lx += 34 + t.length * 6.4;
    });

    // best badge, top right
    const bestCol = s.phase === 'return' ? 'var(--ok)' : s.phase === 'bestup' ? 'var(--accent)' : 'var(--muted)';
    kids.push(svg('text', { x: W - 14, y: 19, 'text-anchor': 'end', style: BADGE + ';fill:' + bestCol },
      (s.phase === 'return' ? 'answer ' : 'best ') + (s.best == null ? '' : s.best)));

    // row labels
    kids.push(svg('text', { x: X0 - 12, y: NY + NH / 2 + 4, 'text-anchor': 'end', style: RLBL + ';fill:var(--muted)' }, 'nums'));
    kids.push(svg('text', { x: X0 - 12, y: DY + DH / 2 + 4, 'text-anchor': 'end', style: RLBL + ';fill:var(--muted)' }, 'dp'));

    // nums row: current --accent, valid predecessors --ok dashed
    NUMS.forEach((v, k) => {
      const isCur = k === i;
      const isCand = candSet.has(k);
      let stroke = 'var(--line)', sw = 1, dash = '', tcol = 'var(--ink)';
      if (isCur) { stroke = 'var(--accent)'; sw = 2; tcol = 'var(--accent)'; }
      else if (isCand) { stroke = 'var(--ok)'; sw = 2; dash = ';stroke-dasharray:4 3'; }
      else if (i != null && k > i) { tcol = 'var(--muted)'; }
      kids.push(svg('rect', { x: cellX(k), y: NY, width: CW, height: NH, rx: 7, style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + sw + dash }));
      kids.push(svg('text', { x: ctr(k), y: NY + NH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + tcol }, v));
    });

    // relax arc: source dp cell up and over into the cell being written
    if (s.phase === 'relax' && s.src != null && i != null) {
      const x1 = ctr(s.src), x2 = ctr(i), yTop = DY - 3, midX = (x1 + x2) / 2;
      kids.push(svg('path', { d: 'M ' + x1 + ' ' + yTop + ' Q ' + midX + ' ' + APEX_Y + ' ' + x2 + ' ' + yTop, style: 'fill:none;stroke:var(--accent);stroke-width:2' }));
      kids.push(svg('polygon', { points: x2 + ',' + yTop + ' ' + (x2 - 5) + ',' + (yTop - 8) + ' ' + (x2 + 5) + ',' + (yTop - 8), style: 'fill:var(--accent)' }));
      kids.push(svg('text', { x: midX, y: APEX_Y + 2, 'text-anchor': 'middle', style: ARC + ';fill:var(--accent)' }, 'dp[' + s.src + '] + 1'));
    }

    // dp row
    s.dp.forEach((v, k) => {
      const isCur = k === i && (s.phase === 'relax' || s.phase === 'bestup');
      const isGuardCur = k === i && s.phase === 'guard';
      const isSrc = k === s.src && s.phase === 'relax';
      const isAns = s.phase === 'return' && s.answerIdx.includes(k);
      let stroke = 'var(--line)', fill = 'var(--panel)', tcol = 'var(--muted)', sw = 1, dash = '';
      if (isAns) { stroke = 'var(--ok)'; fill = 'color-mix(in srgb, var(--ok) 15%, transparent)'; tcol = 'var(--ok)'; sw = 2.4; }
      else if (isCur) { stroke = 'var(--accent)'; fill = 'color-mix(in srgb, var(--accent) 14%, transparent)'; tcol = 'var(--accent)'; sw = 2.4; }
      else if (isSrc) { stroke = 'var(--accent)'; tcol = 'var(--ink)'; sw = 2; dash = ';stroke-dasharray:4 3'; }
      else if (isGuardCur) { stroke = 'var(--accent)'; tcol = 'var(--accent)'; sw = 2; }
      else if (i != null && k < i) { tcol = 'var(--ink)'; }
      else if (i != null && k > i) { tcol = 'var(--muted)'; }
      else { tcol = 'var(--ink)'; }
      kids.push(svg('rect', { x: cellX(k), y: DY, width: CW, height: DH, rx: 7, style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw + dash }));
      kids.push(svg('text', { x: ctr(k), y: DY + DH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + tcol }, v));
      const idxCol = k === i ? 'var(--accent)' : isAns ? 'var(--ok)' : 'var(--muted)';
      kids.push(svg('text', { x: ctr(k), y: IDX_Y, 'text-anchor': 'middle', style: IDX + ';fill:' + idxCol }, k));
    });

    // bottom formula
    let form = '', fcol = 'var(--muted)';
    if (s.phase === 'relax') { form = 'dp[' + i + '] = dp[' + s.src + '] + 1 = ' + s.dp[i]; fcol = 'var(--accent)'; }
    else if (s.phase === 'return') { form = 'answer = max(dp) = ' + s.best; fcol = 'var(--ok)'; }
    else if (s.phase === 'guard') { form = s.cand.length ? 'relax dp[' + i + '] over j in {' + s.cand.join(', ') + '}' : 'no earlier j with nums[j] < nums[' + i + ']'; }
    if (form) kids.push(svg('text', { x: W / 2, y: H - 12, 'text-anchor': 'middle', style: FORM + ';fill:' + fcol }, form));

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});

// ---- approach 2: patience tails on nums = [10,9,2,5,3,7,101,18]. The stream runs on top,
// the tails strip below. Each x runs lower_bound: land on the first tail >= x and overwrite
// it, or append past the end. The length badge grows only on append. The closing caption
// warns that the tails contents are NOT the LIS, only tails.size() is the answer.
registerAnim('p58-tails', (ctx) => {
  const NUMS = [10, 9, 2, 5, 3, 7, 101, 18];
  const N = NUMS.length;

  function lowerBound(arr, x) {
    let lo = 0, hi = arr.length;
    while (lo < hi) { const mid = (lo + hi) >> 1; if (arr[mid] < x) lo = mid + 1; else hi = mid; }
    return lo;
  }

  function buildStates() {
    const tails = [];
    const states = [];
    const snap = (o) => states.push(Object.assign({
      tails: tails.slice(), xi: null, x: null, slot: null, atEnd: false, phase: 'find', oldVal: null,
    }, o));

    snap({ line: 3, phase: 'init', tails: [],
      caption: 'tails starts empty. tails[k] will hold the smallest tail of any run of length k + 1.' });

    for (let xi = 0; xi < N; ++xi) {
      const x = NUMS[xi];
      const slot = lowerBound(tails, x);
      const atEnd = slot === tails.length;
      snap({ line: 5, phase: 'find', xi, x, tails: tails.slice(), slot, atEnd,
        caption: atEnd
          ? x + ': no tail is >= ' + x + ', lower_bound runs off the end.'
          : x + ': first tail >= ' + x + ' is ' + tails[slot] + ' at slot ' + slot + '.' });
      if (atEnd) {
        tails.push(x);
        snap({ line: 7, phase: 'append', xi, x, tails: tails.slice(), slot,
          caption: 'append ' + x + ', the longest run grows to length ' + tails.length + '.' });
      } else {
        const oldVal = tails[slot];
        tails[slot] = x;
        snap({ line: 9, phase: 'replace', xi, x, tails: tails.slice(), slot, oldVal,
          caption: 'overwrite ' + oldVal + ' with ' + x + '. a length-' + (slot + 1) + ' run can end lower now, length holds at ' + tails.length + '.' });
      }
    }

    snap({ line: 12, phase: 'return', tails: tails.slice(),
      caption: 'return tails.size() = ' + tails.length + '. tails reads ' + tails.join(', ') + ' here, but trust only its length, not its contents.' });
    return states;
  }

  const W = 720, H = 274;
  const X0 = 70, GAP = 8;
  const NCW = 62, NH = 34, NY = 62;         // nums stream row
  const TCW = 66, TH = 48, TY = 162;        // tails strip
  const T_IDX_Y = TY + TH + 16;
  const numX = (k) => X0 + k * (NCW + GAP);
  const numC = (k) => numX(k) + NCW / 2;
  const tX = (k) => X0 + k * (TCW + GAP);
  const tC = (k) => tX(k) + TCW / 2;

  const LEG = 'font:11px ui-monospace,monospace';
  const NVAL = 'font:600 15px ui-monospace,monospace';
  const TVAL = 'font:600 18px ui-monospace,monospace';
  const RLBL = 'font:600 11px ui-monospace,monospace';
  const IDX = 'font:11px ui-monospace,monospace';
  const BADGE = 'font:600 13px ui-monospace,monospace';
  const ARC = 'font:700 11px ui-monospace,monospace';
  const FORM = 'font:13px ui-monospace,monospace';
  const WAS = 'font:600 11px ui-monospace,monospace';

  function render(s) {
    const kids = [];

    // legend
    const leg = [['current x', 'var(--accent)', false], ['append', 'var(--ok)', false], ['overwrite', 'var(--accent)', true]];
    let lx = 12;
    leg.forEach(([t, col, dashed]) => {
      kids.push(svg('rect', { x: lx, y: 8, width: 13, height: 13, rx: 3, style: 'fill:none;stroke:' + col + ';stroke-width:1.8' + (dashed ? ';stroke-dasharray:3 2' : '') }));
      kids.push(svg('text', { x: lx + 18, y: 19, style: LEG + ';fill:var(--muted)' }, t));
      lx += 34 + t.length * 6.6;
    });

    // length badge, top right
    const grew = s.phase === 'append';
    const lenCol = s.phase === 'return' ? 'var(--ok)' : grew ? 'var(--accent)' : 'var(--muted)';
    kids.push(svg('text', { x: W - 14, y: 20, 'text-anchor': 'end', style: BADGE + ';fill:' + lenCol }, 'length = ' + s.tails.length));

    // nums stream row
    kids.push(svg('text', { x: X0 - 12, y: NY + NH / 2 + 4, 'text-anchor': 'end', style: RLBL + ';fill:var(--muted)' }, 'nums'));
    NUMS.forEach((v, k) => {
      const isCur = k === s.xi;
      const done = (s.xi != null && k < s.xi) || s.phase === 'return';
      let stroke = 'var(--line)', sw = 1, tcol = 'var(--ink)';
      if (isCur) { stroke = 'var(--accent)'; sw = 2; tcol = 'var(--accent)'; }
      else if (done) { tcol = 'var(--muted)'; }
      else if (s.xi != null && k > s.xi) { tcol = 'var(--muted)'; }
      kids.push(svg('rect', { x: numX(k), y: NY, width: NCW, height: NH, rx: 6, style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + sw }));
      kids.push(svg('text', { x: numC(k), y: NY + NH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: NVAL + ';fill:' + tcol }, v));
    });

    // left label for the tails row: the active x, or 'tails' at rest
    if (s.x != null) {
      kids.push(svg('text', { x: X0 - 12, y: TY + TH / 2 + 4, 'text-anchor': 'end', style: RLBL + ';fill:var(--accent)' }, 'x = ' + s.x));
    } else {
      kids.push(svg('text', { x: X0 - 12, y: TY + TH / 2 + 4, 'text-anchor': 'end', style: RLBL + ';fill:var(--muted)' }, 'tails'));
    }

    // lower_bound marker: an arrow into the target slot, or a dashed ghost cell past the end
    if (s.phase === 'find') {
      const col = 'var(--accent)';
      const px = s.atEnd ? tC(s.tails.length) : tC(s.slot);
      if (s.atEnd) {
        kids.push(svg('rect', { x: tX(s.tails.length), y: TY, width: TCW, height: TH, rx: 7, style: 'fill:none;stroke:var(--ok);stroke-width:2;stroke-dasharray:4 3' }));
        kids.push(svg('text', { x: px, y: TY + TH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: TVAL + ';fill:var(--ok)' }, '?'));
      }
      const ay0 = TY - 34, ay1 = TY - 4;
      kids.push(svg('line', { x1: px, y1: ay0, x2: px, y2: ay1, style: 'stroke:' + col + ';stroke-width:2' }));
      kids.push(svg('polygon', { points: px + ',' + (ay1 + 6) + ' ' + (px - 5) + ',' + (ay1 - 3) + ' ' + (px + 5) + ',' + (ay1 - 3), style: 'fill:' + col }));
      kids.push(svg('text', { x: px, y: ay0 - 4, 'text-anchor': 'middle', style: ARC + ';fill:' + col }, s.atEnd ? 'append here' : 'lower_bound'));
    }

    // empty placeholder
    if (s.tails.length === 0 && s.phase !== 'find') {
      kids.push(svg('rect', { x: tX(0), y: TY, width: TCW, height: TH, rx: 7, style: 'fill:none;stroke:var(--line);stroke-width:1;stroke-dasharray:3 3' }));
      kids.push(svg('text', { x: tC(0), y: TY + TH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: RLBL + ';fill:var(--muted)' }, 'empty'));
    }

    // tails strip
    s.tails.forEach((v, k) => {
      const isTarget = s.phase === 'find' && !s.atEnd && k === s.slot;
      const isAppend = s.phase === 'append' && k === s.slot;
      const isReplace = s.phase === 'replace' && k === s.slot;
      let stroke = 'var(--line)', fill = 'var(--panel)', tcol = 'var(--ink)', sw = 1, dash = '';
      if (isAppend) { stroke = 'var(--ok)'; fill = 'color-mix(in srgb, var(--ok) 15%, transparent)'; tcol = 'var(--ok)'; sw = 2.4; }
      else if (isReplace) { stroke = 'var(--accent)'; fill = 'color-mix(in srgb, var(--accent) 14%, transparent)'; tcol = 'var(--accent)'; sw = 2.4; }
      else if (isTarget) { stroke = 'var(--accent)'; tcol = 'var(--accent)'; sw = 2; dash = ';stroke-dasharray:4 3'; }
      else if (s.phase === 'return') { stroke = 'var(--ok)'; tcol = 'var(--ok)'; sw = 1.6; }
      kids.push(svg('rect', { x: tX(k), y: TY, width: TCW, height: TH, rx: 7, style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw + dash }));
      kids.push(svg('text', { x: tC(k), y: TY + TH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: TVAL + ';fill:' + tcol }, v));
      kids.push(svg('text', { x: tC(k), y: T_IDX_Y, 'text-anchor': 'middle', style: IDX + ';fill:var(--muted)' }, k));
      if (isReplace) {
        kids.push(svg('text', { x: tC(k), y: TY - 8, 'text-anchor': 'middle', style: WAS + ';fill:var(--muted)' }, 'was ' + s.oldVal));
      }
    });

    // bottom formula
    let form = '', fcol = 'var(--muted)';
    if (s.phase === 'find') { form = 'lower_bound(tails, ' + s.x + ') -> ' + (s.atEnd ? 'end' : 'slot ' + s.slot); fcol = 'var(--accent)'; }
    else if (s.phase === 'append') { form = 'tails.push_back(' + s.x + ')'; fcol = 'var(--ok)'; }
    else if (s.phase === 'replace') { form = 'tails[' + s.slot + '] = ' + s.x; fcol = 'var(--accent)'; }
    else if (s.phase === 'return') { form = 'answer = tails.size() = ' + s.tails.length; fcol = 'var(--ok)'; }
    if (form) kids.push(svg('text', { x: W / 2, y: H - 12, 'text-anchor': 'middle', style: FORM + ';fill:' + fcol }, form));

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
