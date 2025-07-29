'use strict';

// Bottom-up coin change for coins [1,2,5], amount 7. A strip of cells dp[0..7] fills
// left to right. The cell being written is --accent, its source dp[a - c] is outlined,
// and an arc of length c connects them. Unreachable cells hold the sentinel amount + 1
// (= 8). The interesting amounts show per-coin relaxation, the routine ones are batched.
registerAnim('p55-dp', (ctx) => {
  const COINS = [1, 2, 5];
  const AMOUNT = 7;
  const SENT = AMOUNT + 1;            // 8, the "unreachable" sentinel

  // authored in execution order. dp arrays are the post-operation snapshot. cur = cell
  // being written, src = dp[a - c] read, prev = dp[cur] before this coin, win = improved.
  const states = [
    { line: 3, cur: null, src: null, coin: null, prev: null, win: false, done: false,
      dp: [SENT, SENT, SENT, SENT, SENT, SENT, SENT, SENT],
      caption: 'seed the whole table with the sentinel amount + 1 = 8. every amount reads as unreachable until proven otherwise.' },
    { line: 4, cur: 0, src: null, coin: null, prev: null, win: false, done: false,
      dp: [0, SENT, SENT, SENT, SENT, SENT, SENT, SENT],
      caption: 'base case. amount 0 needs zero coins, so dp[0] = 0.' },
    { line: 8, cur: 1, src: 0, coin: 1, prev: SENT, win: true, done: false,
      dp: [0, 1, SENT, SENT, SENT, SENT, SENT, SENT],
      caption: 'amount 1. coin 1 steps back to dp[0] = 0, so dp[1] = 1. coins 2 and 5 overshoot and are skipped.' },
    { line: 8, cur: 2, src: 1, coin: 1, prev: SENT, win: true, done: false,
      dp: [0, 1, 2, SENT, SENT, SENT, SENT, SENT],
      caption: 'amount 2. try coin 1 first: dp[1] + 1 = 2, a first candidate.' },
    { line: 8, cur: 2, src: 0, coin: 2, prev: 2, win: true, done: false,
      dp: [0, 1, 1, SENT, SENT, SENT, SENT, SENT],
      caption: 'coin 2 reaches dp[0] = 0 in one hop, giving 1. that beats 2, so dp[2] = 1.' },
    { line: 8, cur: 3, src: 2, coin: 1, prev: SENT, win: true, done: false,
      dp: [0, 1, 1, 2, SENT, SENT, SENT, SENT],
      caption: 'the routine amounts settle the same way. amount 3: coin 1 off dp[2] = 1 gives dp[3] = 2, coin 2 ties.' },
    { line: 8, cur: 4, src: 2, coin: 2, prev: 3, win: true, done: false,
      dp: [0, 1, 1, 2, 2, SENT, SENT, SENT],
      caption: 'amount 4: coin 1 would give 3, but coin 2 off dp[2] = 1 improves dp[4] to 2.' },
    { line: 8, cur: 5, src: 4, coin: 1, prev: SENT, win: true, done: false,
      dp: [0, 1, 1, 2, 2, 3, SENT, SENT],
      caption: 'amount 5. coin 1 off dp[4] = 2 gives a first candidate of 3.' },
    { line: 8, cur: 5, src: 0, coin: 5, prev: 3, win: true, done: false,
      dp: [0, 1, 1, 2, 2, 1, SENT, SENT],
      caption: 'coin 5 leaps all the way back to dp[0] = 0, so dp[5] = 1. coin 2 in between gave 3, no help.' },
    { line: 8, cur: 6, src: 5, coin: 1, prev: SENT, win: true, done: false,
      dp: [0, 1, 1, 2, 2, 1, 2, SENT],
      caption: 'amount 6: coin 1 off dp[5] = 1 gives dp[6] = 2. coin 5 off dp[1] ties.' },
    { line: 8, cur: 7, src: 6, coin: 1, prev: SENT, win: true, done: false,
      dp: [0, 1, 1, 2, 2, 1, 2, 3],
      caption: 'amount 7, the target. coin 1 off dp[6] = 2 gives 3 first.' },
    { line: 8, cur: 7, src: 5, coin: 2, prev: 3, win: true, done: false,
      dp: [0, 1, 1, 2, 2, 1, 2, 2],
      caption: 'coin 2 off dp[5] = 1 beats it, so dp[7] = 2.' },
    { line: 8, cur: 7, src: 2, coin: 5, prev: 2, win: false, done: false,
      dp: [0, 1, 1, 2, 2, 1, 2, 2],
      caption: 'coin 5 off dp[2] = 1 also gives 2, no improvement, so dp[7] stays 2.' },
    { line: 12, cur: null, src: null, coin: null, prev: null, win: false, done: true, answer: 7,
      dp: [0, 1, 1, 2, 2, 1, 2, 2],
      caption: 'dp[7] = 2 is at most 7, not the sentinel, so return 2. five plus two makes seven with two coins.' },
  ];

  const W = 600, H = 250;
  const CW = 52, CH = 44, GAP = 8, X0 = 70, SY = 138;
  const cellX = (i) => X0 + i * (CW + GAP);
  const ctr = (i) => cellX(i) + CW / 2;
  const IDX_Y = SY + CH + 17;
  const APEX_Y = 80;

  const LEG = 'font:11px ui-monospace,monospace';
  const CHIP = 'font:600 14px ui-monospace,monospace';
  const CELLV = 'font:600 18px ui-monospace,monospace';
  const IDX = 'font:11px ui-monospace,monospace';
  const ARC = 'font:700 11px ui-monospace,monospace';
  const FORM = 'font:13px ui-monospace,monospace';

  function render(s) {
    const kids = [];
    const a = s.cur;                          // amount currently being written (= cur index)

    // legend
    const leg = [['writing dp[a]', 'var(--accent)'], ['source dp[a-c]', 'var(--accent)'],
      ['sentinel 8', 'var(--muted)'], ['answer', 'var(--ok)']];
    let lx = 12;
    leg.forEach(([t, col], k) => {
      const dashed = k === 1 || k === 2;
      kids.push(svg('rect', { x: lx, y: 8, width: 13, height: 13, rx: 3,
        style: 'fill:none;stroke:' + col + ';stroke-width:1.8' + (dashed ? ';stroke-dasharray:3 2' : '') }));
      kids.push(svg('text', { x: lx + 18, y: 19, style: LEG + ';fill:var(--muted)' }, t));
      lx += 34 + t.length * 6.4;
    });

    // coin chips, dimmed when they overshoot the current amount, accent when in use
    kids.push(svg('text', { x: 12, y: 51, style: LEG + ';fill:var(--muted)' }, 'coins'));
    let cxx = 56;
    COINS.forEach((c) => {
      const active = s.coin === c;
      const over = a != null && c > a;
      const col = active ? 'var(--accent)' : over ? 'var(--line)' : 'var(--muted)';
      kids.push(svg('rect', { x: cxx, y: 36, width: 30, height: 24, rx: 5,
        style: 'fill:' + (active ? 'color-mix(in srgb, var(--accent) 14%, transparent)' : 'var(--panel)') +
          ';stroke:' + col + ';stroke-width:' + (active ? 2 : 1) }));
      kids.push(svg('text', { x: cxx + 15, y: 52, 'text-anchor': 'middle', style: CHIP + ';fill:' + col }, c));
      cxx += 38;
    });

    // arc from source cell up and over to the cell being written, length = coin value
    if (s.src != null && s.cur != null) {
      const x1 = ctr(s.src), x2 = ctr(s.cur), yTop = SY - 3, midX = (x1 + x2) / 2;
      const arcCol = s.win ? 'var(--accent)' : 'var(--muted)';
      const dash = s.win ? '' : ';stroke-dasharray:4 3';
      kids.push(svg('path', { d: 'M ' + x1 + ' ' + yTop + ' Q ' + midX + ' ' + APEX_Y + ' ' + x2 + ' ' + yTop,
        style: 'fill:none;stroke:' + arcCol + ';stroke-width:2' + dash }));
      // arrowhead pointing down into the target cell
      kids.push(svg('polygon', { points: x2 + ',' + yTop + ' ' + (x2 - 5) + ',' + (yTop - 8) + ' ' + (x2 + 5) + ',' + (yTop - 8),
        style: 'fill:' + arcCol }));
      kids.push(svg('text', { x: midX, y: APEX_Y + 2, 'text-anchor': 'middle', style: ARC + ';fill:' + arcCol }, '+coin ' + s.coin));
    }

    // dp strip
    s.dp.forEach((v, i) => {
      const sent = v === SENT;
      const isAnswer = s.done && i === s.answer;
      const isCur = !s.done && i === s.cur;
      const isSrc = i === s.src;
      let stroke = 'var(--line)', fill = 'var(--panel)', tcol = 'var(--muted)', sw = 1, dash = '';
      if (isAnswer) { stroke = 'var(--ok)'; fill = 'color-mix(in srgb, var(--ok) 15%, transparent)'; tcol = 'var(--ok)'; sw = 2.4; }
      else if (isCur) { stroke = 'var(--accent)'; fill = 'color-mix(in srgb, var(--accent) 14%, transparent)'; tcol = 'var(--accent)'; sw = 2.4; }
      else if (isSrc) { stroke = 'var(--accent)'; tcol = 'var(--ink)'; sw = 2; dash = ';stroke-dasharray:4 3'; }
      else if (sent) { stroke = 'var(--line)'; tcol = 'var(--muted)'; sw = 1; dash = ';stroke-dasharray:3 3'; }
      else { tcol = 'var(--ink)'; }
      kids.push(svg('rect', { x: cellX(i), y: SY, width: CW, height: CH, rx: 7,
        style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw + dash }));
      kids.push(svg('text', { x: ctr(i), y: SY + CH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: CELLV + ';fill:' + tcol }, v));
      // index label
      const idxCol = isCur ? 'var(--accent)' : isAnswer ? 'var(--ok)' : 'var(--muted)';
      kids.push(svg('text', { x: ctr(i), y: IDX_Y, 'text-anchor': 'middle', style: IDX + ';fill:' + idxCol }, i));
    });

    // left row label
    kids.push(svg('text', { x: 40, y: SY + CH / 2 + 5, 'text-anchor': 'end', style: LEG + ';fill:var(--muted)' }, 'dp'));

    // bottom formula: the relaxation with this step's numbers, or the final return
    if (s.done) {
      kids.push(svg('text', { x: W / 2, y: H - 10, 'text-anchor': 'middle', style: FORM + ';fill:var(--ok)' },
        'dp[7] = 2  <=  7, return 2'));
    } else if (s.src != null) {
      const srcVal = s.dp[s.src];
      const res = s.dp[s.cur];
      const pv = s.prev === SENT ? '8' : String(s.prev);
      const txt = 'dp[' + s.cur + '] = min(' + pv + ', dp[' + s.src + '] + 1) = min(' + pv + ', ' + srcVal + ' + 1) = ' + res;
      kids.push(svg('text', { x: W / 2, y: H - 10, 'text-anchor': 'middle', style: FORM + ';fill:var(--muted)' }, txt));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states, render };
});
