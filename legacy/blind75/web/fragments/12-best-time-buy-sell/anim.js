'use strict';

// Sweep prices left to right, holding the cheapest buy seen so far. Each day the
// diff = price - lowest is the profit of selling today. the running best (a green
// bracket from buy day to sell day) jumps whenever a bigger diff appears.
registerAnim('p12-stock', (ctx) => {
  const PRICES = [7, 1, 5, 3, 6, 4];

  const VAL = 'font:600 16px ui-monospace,monospace;fill:var(--ink)';
  const MONO = 'font:13px ui-monospace,monospace';
  const TAG = 'font:700 11px ui-monospace,monospace';
  const LEG = 'font:11px ui-monospace,monospace;fill:var(--muted)';

  // run the real algorithm, one snapshot per executed line
  function buildStates(prices) {
    const states = [];
    const n = prices.length;
    let result = 0, lowest = prices[0], lowestIdx = 0, bestBuy = null, bestSell = null;
    const push = (o) => states.push(Object.assign(
      { prices, pos: null, lowestIdx, lowest, diff: null, result, bestBuy, bestSell, flash: false }, o));

    push({ line: 3, phase: 'init', lowestIdx: null, lowest: null,
      caption: 'best profit starts at 0. we never take a losing trade, so 0 is the floor.' });
    push({ line: 4, phase: 'init',
      caption: 'seed lowest at day 0 price ' + prices[0] + ', the only buy point seen so far.' });

    for (let pos = 1; pos < n; ++pos) {
      const price = prices[pos];
      const diff = price - lowest;
      push({ line: 6, phase: 'diff', pos, diff,
        caption: 'day ' + pos + ' price ' + price + '. diff = ' + price + ' - ' + lowest + ' = ' + diff
          + (diff < 0 ? ', selling into a loss.' : '.') });
      if (diff > result) {
        push({ line: 7, phase: 'check', pos, diff,
          caption: diff + ' beats best ' + result + ', a new high-water trade.' });
        result = diff; bestBuy = lowestIdx; bestSell = pos;
        push({ line: 8, phase: 'best', pos, diff, flash: true,
          caption: 'record best = ' + result + ', buy day ' + bestBuy + ' at ' + prices[bestBuy]
            + ', sell day ' + pos + ' at ' + price + '.' });
      } else {
        push({ line: 7, phase: 'check', pos, diff,
          caption: diff + ' does not beat best ' + result + (diff < 0 ? ', a down day never wins.' : ', no update.') });
      }
      const moved = price < lowest;
      if (moved) { lowest = price; lowestIdx = pos; }
      push({ line: 10, phase: 'update', pos, diff,
        caption: moved
          ? price + ' is the cheapest price yet, lowest moves to day ' + pos + '. later sells buy in here.'
          : price + ' is not below ' + lowest + ', lowest stays at day ' + lowestIdx + '.' });
    }

    push({ line: 12, phase: 'return',
      caption: bestSell != null
        ? 'loop done. return best = ' + result + ', buy ' + prices[bestBuy] + ' on day ' + bestBuy
          + ', sell ' + prices[bestSell] + ' on day ' + bestSell + '.'
        : 'loop done. no sell beats holding, so best stays 0.' });
    return states;
  }

  function render(s) {
    const W = 680, H = 266, M = 34, baseline = 210, railY = 66, barMaxH = 126;
    const prices = s.prices, n = prices.length;
    const maxP = Math.max.apply(null, prices) || 1;
    const scale = barMaxH / maxP;
    const slotW = (W - 2 * M) / n;
    const BW = Math.min(52, slotW * 0.6);
    const cx = (i) => M + slotW * (i + 0.5);
    const topY = (i) => baseline - prices[i] * scale;
    const kids = [];

    // legend
    let lx = M;
    [['lowest / buy', 'var(--ok)'], ['today', 'var(--accent)']].forEach(([txt, col]) => {
      kids.push(svg('rect', { x: lx, y: 9, width: 12, height: 12, rx: 2, style: 'fill:' + col + ';opacity:0.85' }));
      kids.push(svg('text', { x: lx + 18, y: 19, style: LEG }, txt));
      lx += txt.length * 7 + 40;
    });

    // numeric readout: diff (left), best (right)
    if (s.diff != null) {
      const dcol = s.diff < 0 ? 'var(--muted)' : (s.phase === 'best' ? 'var(--ok)' : 'var(--accent)');
      kids.push(svg('text', { x: M, y: 42, style: MONO + ';fill:var(--muted)' },
        'diff = ',
        svg('tspan', { style: 'fill:var(--ink)' }, String(prices[s.pos])),
        ' - ',
        svg('tspan', { style: 'fill:var(--ok)' }, String(s.lowest)),
        ' = ',
        svg('tspan', { style: 'fill:' + dcol + ';font-weight:700' }, String(s.diff))));
    }
    kids.push(svg('text', { x: W - M, y: 42, 'text-anchor': 'end', style: MONO },
      svg('tspan', { style: 'fill:var(--muted)' }, 'best = '),
      svg('tspan', { style: 'fill:var(--ok);font-weight:700' }, String(s.result))));

    // baseline
    kids.push(svg('line', { x1: M, y1: baseline, x2: W - M, y2: baseline, style: 'stroke:var(--line);stroke-width:1' }));

    // best-profit bracket, jumps when a bigger diff appears
    if (s.bestSell != null && s.result > 0) {
      const bx = cx(s.bestBuy), sx = cx(s.bestSell), col = 'var(--ok)', bw = s.flash ? 3 : 2;
      kids.push(svg('line', { x1: bx, y1: railY, x2: sx, y2: railY, style: 'stroke:' + col + ';stroke-width:' + bw }));
      kids.push(svg('line', { x1: bx, y1: railY, x2: bx, y2: topY(s.bestBuy) - 2, style: 'stroke:' + col + ';stroke-width:' + bw + ';stroke-dasharray:3 3' }));
      kids.push(svg('line', { x1: sx, y1: railY, x2: sx, y2: topY(s.bestSell) - 2, style: 'stroke:' + col + ';stroke-width:' + bw + ';stroke-dasharray:3 3' }));
      kids.push(svg('text', { x: (bx + sx) / 2, y: railY - 7, 'text-anchor': 'middle', style: 'font:700 13px ui-monospace,monospace;fill:' + col }, '+' + s.result));
    }

    // price bars
    prices.forEach((p, i) => {
      const isToday = s.pos === i, isLow = s.lowestIdx === i, isSell = s.flash && s.bestSell === i;
      let stroke = 'var(--line)', sw = 1, fill = 'var(--panel)';
      if (isLow) { stroke = 'var(--ok)'; sw = 2.4; fill = 'color-mix(in srgb, var(--ok) 12%, var(--panel))'; }
      if (isToday) { stroke = 'var(--accent)'; sw = 2.4; fill = 'color-mix(in srgb, var(--accent) 12%, var(--panel))'; }
      if (isSell) { stroke = 'var(--ok)'; sw = 3; fill = 'color-mix(in srgb, var(--ok) 26%, var(--panel))'; }
      const t = topY(i);
      kids.push(svg('rect', { x: cx(i) - BW / 2, y: t, width: BW, height: baseline - t, rx: 4,
        style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
      kids.push(svg('text', { x: cx(i), y: t - 7, 'text-anchor': 'middle', style: VAL }, p));
      kids.push(svg('text', { x: cx(i), y: baseline + 17, 'text-anchor': 'middle', style: LEG }, 'd' + i));
    });

    // buy / today tags under the bars (stack if the same cell)
    if (s.lowestIdx != null) {
      kids.push(svg('text', { x: cx(s.lowestIdx), y: baseline + 31, 'text-anchor': 'middle', style: TAG + ';fill:var(--ok)' }, 'low'));
    }
    if (s.pos != null) {
      kids.push(svg('text', { x: cx(s.pos), y: baseline + 44, 'text-anchor': 'middle', style: TAG + ';fill:var(--accent)' }, 'today'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  // play-with-it: edit the price series and re-run the sweep
  const input = h('input', { class: 'mini', type: 'text', value: PRICES.join(','), 'aria-label': 'prices' });
  input.style.width = '150px';
  const run = h('button', { class: 'mini', type: 'button' }, 'run');
  const apply = () => {
    const arr = input.value.split(',').map((x) => parseInt(x.trim(), 10)).filter((x) => Number.isFinite(x) && x >= 0);
    if (arr.length < 1) return;
    ctx.reset(buildStates(arr.slice(0, 9)));
  };
  run.addEventListener('click', apply);
  input.addEventListener('keydown', (e) => { if (e.key === 'Enter') { e.preventDefault(); apply(); } });
  const controls = h('div', {}, input, run);

  return { states: buildStates(PRICES), render, controls };
});
