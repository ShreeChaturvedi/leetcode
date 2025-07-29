'use strict';

// Scan "([{}])" then a failing "([)]". The input sits as a row of char boxes on the
// left, the stack grows as a vertical column on the right. An opener pushes its
// expected closer (--accent), a matching closer settles the top (--ok) then pops it,
// a mismatch flashes the pair (--bad). The valid run ends on an empty stack in --ok.
registerAnim('p24-stack', (ctx) => {
  const BW = 46, BH = 46, BGAP = 8, BX0 = 24, BY = 56;      // input char boxes
  const CW = 64, CH = 44, CX = 470, BASEY = 250, MAXD = 3;   // stack cells
  const CLEFT = CX - CW / 2, CRIGHT = CX + CW / 2;
  const CTOP = BASEY - MAXD * CH;

  const CHARF = 'font:600 22px ui-monospace,monospace';
  const LBL = 'font:11px ui-monospace,monospace;fill:var(--muted)';
  const SLBL = 'font:600 12px ui-monospace,monospace;fill:var(--ink)';
  const PTR = 'font:700 11px ui-monospace,monospace';
  const RES = 'font:700 18px ui-monospace,monospace';

  const closerOf = { '(': ')', '[': ']', '{': '}' };

  // run the real algorithm on one string, one snapshot per line executed
  function runOne(str, states, initCaption) {
    const stack = [];
    const push = (o) => states.push(Object.assign({ str, stack: stack.slice() }, o));
    push({ idx: -1, phase: 'init', line: 4, caption: initCaption });
    for (let i = 0; i < str.length; ++i) {
      const c = str[i];
      if (c in closerOf) {
        const line = c === '(' ? 6 : c === '[' ? 7 : 8;
        stack.push(closerOf[c]);
        push({ idx: i, phase: 'push', line,
          caption: "'" + c + "' opens. push its partner '" + closerOf[c] + "', the closer we now owe." });
      } else {
        const top = stack.length ? stack[stack.length - 1] : null;
        if (top !== c) {
          push({ idx: i, phase: 'mismatch', line: 9, result: false,
            caption: top === null
              ? "'" + c + "' closes, but the stack is empty. no opener to match, return false."
              : "'" + c + "' closes, but the top owes '" + top + "'. wrong order, return false." });
          return;
        }
        push({ idx: i, phase: 'match', line: 9,
          caption: "'" + c + "' closes and the top owes '" + c + "'. they match." });
        stack.pop();
        push({ idx: i, phase: 'pop', line: 10, caption: 'pop the top, that pair is closed.' });
      }
    }
    push({ idx: str.length, phase: 'success', line: 12, result: true,
      caption: 'end of string with an empty stack. every opener closed in order, return true.' });
  }

  function buildStates() {
    const states = [];
    runOne('([{}])', states, 'scan left to right with an empty stack, holding the closers still owed.');
    runOne('([)]', states, 'new input "([)]". reset to an empty stack and scan again.');
    return states;
  }

  function render(s) {
    const W = 560, H = 300;
    const out = [];
    const chars = s.str.split('');

    // legend
    const leg = [['push', 'var(--accent)'], ['match', 'var(--ok)'], ['mismatch', 'var(--bad)']];
    let lx = 20;
    leg.forEach(([t, col]) => {
      out.push(svg('rect', { x: lx, y: 10, width: 12, height: 12, rx: 3, style: 'fill:none;stroke:' + col + ';stroke-width:2.5' }));
      out.push(svg('text', { x: lx + 18, y: 20, style: LBL }, t));
      lx += 100;
    });

    // input label
    out.push(svg('text', { x: BX0, y: 46, style: LBL }, 'input'));

    // connector from the current char to the stack top (push / match / mismatch)
    const linkPhase = s.phase === 'push' || s.phase === 'match' || s.phase === 'mismatch';
    if (linkPhase && s.idx >= 0 && s.stack.length > 0) {
      const col = s.phase === 'push' ? 'var(--accent)' : s.phase === 'match' ? 'var(--ok)' : 'var(--bad)';
      const x0 = BX0 + s.idx * (BW + BGAP) + BW;
      const y0 = BY + BH / 2;
      const topY = BASEY - s.stack.length * CH + CH / 2;
      const dash = s.phase === 'push' ? '' : ';stroke-dasharray:4 3';
      out.push(svg('line', { x1: x0, y1: y0, x2: CLEFT, y2: topY, style: 'stroke:' + col + ';stroke-width:2' + dash }));
      if (s.phase === 'push') {
        out.push(svg('polygon', { points: CLEFT + ',' + topY + ' ' + (CLEFT - 9) + ',' + (topY - 5) + ' ' + (CLEFT - 9) + ',' + (topY + 5), style: 'fill:' + col }));
      }
    }

    // input char boxes
    chars.forEach((ch, i) => {
      const x = BX0 + i * (BW + BGAP);
      let stroke = 'var(--line)', tcol = 'var(--line)', w = 1.2;
      if (s.phase === 'success') { stroke = 'var(--ok)'; tcol = 'var(--ok)'; w = 1.6; }
      else if (i === s.idx && s.phase === 'push') { stroke = 'var(--accent)'; tcol = 'var(--accent)'; w = 2.4; }
      else if (i === s.idx && s.phase === 'match') { stroke = 'var(--ok)'; tcol = 'var(--ok)'; w = 2.4; }
      else if (i === s.idx && s.phase === 'mismatch') { stroke = 'var(--bad)'; tcol = 'var(--bad)'; w = 2.4; }
      else if (i <= s.idx) { tcol = 'var(--muted)'; }
      out.push(svg('rect', { x, y: BY, width: BW, height: BH, rx: 6, style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + w }));
      out.push(svg('text', { x: x + BW / 2, y: BY + BH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: CHARF + ';fill:' + tcol }, ch));
    });

    // stack labels
    out.push(svg('text', { x: CX, y: CTOP - 22, 'text-anchor': 'middle', style: SLBL }, 'stack'));
    out.push(svg('text', { x: CX, y: CTOP - 8, 'text-anchor': 'middle', style: LBL }, 'closers owed'));

    // container: open-top box, turns --ok when it ends empty
    const emptyOk = s.phase === 'success';
    const wallCol = emptyOk ? 'var(--ok)' : 'var(--line)';
    const wallW = emptyOk ? 2.4 : 1.5;
    out.push(svg('path', { d: 'M ' + CLEFT + ' ' + CTOP + ' L ' + CLEFT + ' ' + BASEY + ' L ' + CRIGHT + ' ' + BASEY + ' L ' + CRIGHT + ' ' + CTOP,
      style: 'fill:none;stroke:' + wallCol + ';stroke-width:' + wallW }));

    // empty marker
    if (s.stack.length === 0) {
      out.push(svg('text', { x: CX, y: (CTOP + BASEY) / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: 'font:italic 13px ui-monospace,monospace;fill:' + (emptyOk ? 'var(--ok)' : 'var(--muted)') }, 'empty'));
    }

    // stack cells, bottom -> top
    s.stack.forEach((cl, k) => {
      const isTop = k === s.stack.length - 1;
      const cy = BASEY - (k + 1) * CH;
      let stroke = 'var(--line)', tcol = 'var(--ink)', w = 1.4;
      if (isTop && s.phase === 'push') { stroke = 'var(--accent)'; tcol = 'var(--accent)'; w = 2.6; }
      else if (isTop && s.phase === 'match') { stroke = 'var(--ok)'; tcol = 'var(--ok)'; w = 2.6; }
      else if (isTop && s.phase === 'mismatch') { stroke = 'var(--bad)'; tcol = 'var(--bad)'; w = 2.6; }
      out.push(svg('rect', { x: CLEFT + 4, y: cy + 3, width: CW - 8, height: CH - 6, rx: 6,
        style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + w }));
      out.push(svg('text', { x: CX, y: cy + CH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: CHARF + ';fill:' + tcol }, cl));
      if (isTop) {
        out.push(svg('line', { x1: CRIGHT + 10, y1: cy + CH / 2, x2: CRIGHT + 2, y2: cy + CH / 2, style: 'stroke:var(--muted);stroke-width:1.4' }));
        out.push(svg('text', { x: CRIGHT + 14, y: cy + CH / 2, 'dominant-baseline': 'central', style: PTR + ';fill:var(--muted)' }, 'top'));
      }
    });

    // result badge (only on the terminal states)
    if (s.result === true || s.result === false) {
      const rc = s.result ? 'var(--ok)' : 'var(--bad)';
      out.push(svg('rect', { x: BX0, y: 188, width: 176, height: 38, rx: 8, style: 'fill:none;stroke:' + rc + ';stroke-width:2' }));
      out.push(svg('text', { x: BX0 + 88, y: 208, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: RES + ';fill:' + rc }, s.result ? 'return true' : 'return false'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, out);
  }

  return { states: buildStates(), render };
});
