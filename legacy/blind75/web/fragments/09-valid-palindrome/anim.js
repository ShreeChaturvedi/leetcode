'use strict';

// Valid palindrome by two pointers. l and r walk inward, non-alphanumeric cells are
// drawn dimmed and skipped, each compared pair flashes ok on a match and bad on a
// mismatch. Every snapshot pins the code line it is executing.
registerAnim('p09-palin', (ctx) => {
  const PANAMA = 'A man, a plan, a canal: Panama';
  const ALNUM = /[a-z0-9]/i;
  const named = (ch) => ch === ' ' ? 'a space' : "'" + ch + "'";
  const lc = (ch) => ch.toLowerCase();

  // run the real algorithm on `str`, one snapshot per line executed
  function buildStates(str) {
    const cells = Array.from(str, (ch) => ({ ch, alnum: ALNUM.test(ch) }));
    const n = cells.length;
    const states = [];
    if (n === 0) {
      states.push({ cells, l: 0, r: 0, flash: 'ok', done: true, line: 12,
        caption: 'empty string, nothing to compare, it is a palindrome.' });
      return states;
    }
    let l = 0, r = n - 1;
    const push = (o) => states.push(Object.assign({ cells, l, r }, o));
    push({ line: 4, caption: 'l starts at index 0, r at index ' + (n - 1) + ', they walk toward each other.' });
    if (l < r) {
      push({ line: 6, focus: true,
        caption: 'read both ends as unsigned char. a negative signed char here would be UB in isalnum and tolower.' });
    }
    while (l < r) {
      const cl = cells[l], cr = cells[r];
      if (!cl.alnum) {
        push({ line: 7, skip: 'l', caption: named(cl.ch) + ' is not alphanumeric, l steps past it.' });
        ++l;
      } else if (!cr.alnum) {
        push({ line: 8, skip: 'r', caption: named(cr.ch) + ' is not alphanumeric, r steps past it.' });
        --r;
      } else if (lc(cl.ch) !== lc(cr.ch)) {
        push({ line: 9, flash: 'bad',
          caption: "'" + cl.ch + "' vs '" + cr.ch + "' differ after lowering, return false." });
        return states;
      } else {
        push({ line: 10, flash: 'ok',
          caption: "'" + cl.ch + "' and '" + cr.ch + "' match after lowering, step both inward." });
        ++l; --r;
      }
    }
    push({ line: 5, end: true, caption: l === r
      ? 'l and r meet at ' + named(cells[l].ch) + ' in the middle, nothing left to compare.'
      : 'l and r have crossed, every pair matched.' });
    push({ line: 12, flash: 'ok', done: true,
      caption: 'no mismatch found, the whole string is a palindrome, return true.' });
    return states;
  }

  // pure full repaint from one state
  function render(s) {
    const W = 700, H = 150, MARGIN = 18;
    const cells = s.cells;
    const n = cells.length || 1;
    const pitch = Math.min(42, (W - 2 * MARGIN) / n);
    const cellW = Math.max(12, pitch - 5);
    const cellH = 40, cellY = 54;
    const bot = cellY + cellH;                 // 94
    const x0 = (W - pitch * n) / 2 + pitch / 2; // center of cell 0
    const cx = (i) => x0 + i * pitch;
    const fs = Math.min(19, cellW * 0.66);
    const kids = [];

    // legend across the top
    const legend = [['match', 'var(--ok)'], ['mismatch', 'var(--bad)'], ['skip', 'var(--muted)']];
    let lx = MARGIN;
    legend.forEach(([txt, col]) => {
      kids.push(svg('rect', { x: lx, y: 14, width: 12, height: 12, rx: 3,
        style: 'fill:none;stroke:' + col + ';stroke-width:2' }));
      kids.push(svg('text', { x: lx + 18, y: 24, style: 'font:11px ui-monospace,monospace;fill:var(--muted)' }, txt));
      lx += 96;
    });

    // cells: dimmed dashed box for non-alphanumeric, solid for letters and digits
    cells.forEach((c, i) => {
      const isL = i === s.l, isR = i === s.r, compared = isL || isR;
      let stroke = 'var(--line)', sw = 1, textFill = c.alnum ? 'var(--ink)' : 'var(--muted)';
      let fill = 'var(--panel)', op = c.alnum ? 1 : 0.55, dash = c.alnum ? null : '3 3';
      if (s.flash === 'ok' && compared) {
        stroke = 'var(--ok)'; sw = 2.5; textFill = 'var(--ok)'; fill = 'color-mix(in srgb, var(--ok) 15%, var(--panel))'; op = 1;
      } else if (s.flash === 'bad' && compared) {
        stroke = 'var(--bad)'; sw = 2.5; textFill = 'var(--bad)'; fill = 'color-mix(in srgb, var(--bad) 15%, var(--panel))'; op = 1;
      } else if (s.done && c.alnum) {
        stroke = 'var(--ok)'; sw = 1.5; textFill = 'var(--ok)'; op = 1;
      } else if (s.focus && compared) {
        stroke = 'var(--accent)'; sw = 2.5; op = 1;
      } else if ((s.skip === 'l' && isL) || (s.skip === 'r' && isR)) {
        stroke = 'var(--muted)'; sw = 2; op = 0.85;
      }
      const rectAttrs = { x: cx(i) - cellW / 2, y: cellY, width: cellW, height: cellH, rx: 6,
        style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw + ';opacity:' + op };
      if (dash) rectAttrs['stroke-dasharray'] = dash;
      kids.push(svg('rect', rectAttrs));
      if (c.ch !== ' ') {
        kids.push(svg('text', { x: cx(i), y: cellY + cellH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central',
          style: 'font:600 ' + fs.toFixed(1) + 'px ui-monospace,monospace;fill:' + textFill + ';opacity:' + op }, c.ch));
      }
    });

    // l and r pointer arrows below the row, pointing up at their cell
    const drawPtr = (idx, label, dx) => {
      if (idx < 0 || idx >= n) return;
      const px = cx(idx) + dx, tipY = bot + 4;
      kids.push(svg('polygon', { points: px + ',' + tipY + ' ' + (px - 5) + ',' + (tipY + 8) + ' ' + (px + 5) + ',' + (tipY + 8),
        style: 'fill:var(--accent)' }));
      kids.push(svg('line', { x1: px, y1: tipY + 8, x2: px, y2: tipY + 20, style: 'stroke:var(--accent);stroke-width:1.5' }));
      kids.push(svg('text', { x: px, y: tipY + 32, 'text-anchor': 'middle',
        style: 'font:700 12px ui-monospace,monospace;fill:var(--accent)' }, label));
    };
    const same = s.l === s.r;
    drawPtr(s.l, 'l', same ? -7 : 0);
    drawPtr(s.r, 'r', same ? 7 : 0);

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  // play with it: type a string, or load either named example
  const input = h('input', { class: 'mini', type: 'text', value: 'race a car', maxlength: 40,
    'aria-label': 'test string', style: 'width:150px' });
  const load = (str) => { input.value = str; ctx.reset(buildStates(str)); };
  const controls = h('div', { style: 'display:flex;gap:6px;align-items:center;flex-wrap:wrap' },
    input,
    h('button', { class: 'mini', type: 'button', onclick: () => ctx.reset(buildStates(input.value)) }, 'test'),
    h('button', { class: 'mini', type: 'button', onclick: () => load(PANAMA) }, 'panama'),
    h('button', { class: 'mini', type: 'button', onclick: () => load('race a car') }, 'race a car'));
  input.addEventListener('keydown', (e) => { if (e.key === 'Enter') ctx.reset(buildStates(input.value)); });

  return { states: buildStates(PANAMA), render, controls };
});
