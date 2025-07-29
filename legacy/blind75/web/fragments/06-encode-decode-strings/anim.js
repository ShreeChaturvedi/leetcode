'use strict';

// Encode + decode a list of strings with a len#payload header per string.
// Phase 1 builds the one visible stream. Phase 2 walks a cursor that reads each
// length, skips the #, and slices exactly len bytes. Delimiter-proof by construction.
registerAnim('p06-codec', () => {
  const CHARS = ['4', '#', 'n', 'e', 'e', 't', '5', '#', 'c', 'o', '#', 'd', 'e', '0', '#'];
  const KIND  = ['H', 'D', 'P', 'P', 'P', 'P', 'H', 'D', 'P', 'P', 'P', 'P', 'P', 'H', 'D'];
  const N = CHARS.length;                 // 15
  const IN = ['neet', 'co#de', '""'];     // display, empty string shown as ""

  const X0 = 40, CELL_W = 36, CELL_H = 44, ROW_Y = 110;
  const posX = (i) => X0 + i * CELL_W + (i < N ? CELL_W / 2 : 0);

  const T_TITLE = 'font:600 13px ui-monospace,monospace';
  const T_CHAR  = 'font:600 19px ui-monospace,monospace';
  const T_IDX   = 'font:10px ui-monospace,monospace;fill:var(--muted)';
  const T_LBL   = 'font:11px ui-monospace,monospace;fill:var(--muted)';
  const T_BOX   = 'font:600 13px ui-monospace,monospace';
  const T_PTR   = 'font:700 12px ui-monospace,monospace;fill:var(--accent)';
  const T_READ  = 'font:600 12px ui-monospace,monospace;fill:var(--muted)';

  // one snapshot per line executed
  function buildStates() {
    const S = [];
    // ---- ENCODE: fold the list into one stream ----
    S.push({ phase: 'e', si: 0, emitted: 1,  hot: [0, 0],   line: 5, caption: 'neet has 4 bytes. write the length header 4.' });
    S.push({ phase: 'e', si: 0, emitted: 2,  hot: [1, 1],   line: 6, caption: 'write # to close the length field.' });
    S.push({ phase: 'e', si: 0, emitted: 6,  hot: [2, 5],   line: 7, caption: 'copy the 4 payload bytes n e e t verbatim, no escaping.' });
    S.push({ phase: 'e', si: 1, emitted: 7,  hot: [6, 6],   line: 5, caption: 'co#de has 5 bytes. write the header 5.' });
    S.push({ phase: 'e', si: 1, emitted: 8,  hot: [7, 7],   line: 6, caption: 'write # to close the length field.' });
    S.push({ phase: 'e', si: 1, emitted: 13, hot: [8, 12],  line: 7, caption: 'copy c o # d e. the payload has a # of its own, copied as plain data.' });
    S.push({ phase: 'e', si: 2, emitted: 14, hot: [13, 13], line: 5, caption: 'the empty string has 0 bytes. write the header 0.' });
    S.push({ phase: 'e', si: 2, emitted: 15, hot: [14, 14], line: 6, caption: 'write #. no payload will follow.' });
    S.push({ phase: 'e', si: 2, emitted: 15, hot: null,     line: 7, caption: '0 payload bytes to copy. 0# alone must still round-trip to an empty string.' });
    S.push({ phase: 'e', si: null, emitted: 15, hot: null,  line: 9, caption: 'return the stream 4#neet5#co#de0#.' });
    // ---- DECODE: cursor walks the stream ----
    S.push({ phase: 'd', i: 0,  len: null, slice: null,    read: null,     out: 0, line: 14, caption: 'decode: cursor i starts at 0, the output list is empty.' });
    S.push({ phase: 'd', i: 1,  len: 4,    slice: null,    read: [0, 0],   out: 0, line: 17, caption: 'read digits from i=0 to the #: 4. len = 4, and i lands on the # at index 1.' });
    S.push({ phase: 'd', i: 2,  len: 4,    slice: null,    read: null,     out: 0, line: 21, caption: 'step past the # at index 1. i = 2, the first payload byte.' });
    S.push({ phase: 'd', i: 2,  len: 4,    slice: [2, 4],  read: null,     out: 1, line: 22, caption: 'slice exactly 4 bytes from i=2: neet.' });
    S.push({ phase: 'd', i: 6,  len: 4,    slice: null,    read: null,     out: 1, line: 23, caption: 'jump the cursor past the 4 payload bytes. i = 6.' });
    S.push({ phase: 'd', i: 7,  len: 5,    slice: null,    read: [6, 6],   out: 1, line: 17, caption: 'read digits from i=6: 5. len = 5, the # at index 7 ends the header.' });
    S.push({ phase: 'd', i: 8,  len: 5,    slice: null,    read: null,     out: 1, line: 21, caption: 'step past the # at index 7. i = 8.' });
    S.push({ phase: 'd', i: 8,  len: 5,    slice: [8, 5],  read: null,     out: 2, line: 22, caption: 'slice exactly 5 bytes: c o # d e. the embedded # sits inside the count, taken as data, never read as a delimiter.' });
    S.push({ phase: 'd', i: 13, len: 5,    slice: null,    read: null,     out: 2, line: 23, caption: 'jump the cursor past the 5 payload bytes. i = 13.' });
    S.push({ phase: 'd', i: 14, len: 0,    slice: null,    read: [13, 13], out: 2, line: 17, caption: 'read digits from i=13: 0. len = 0, the # at index 14 ends the header.' });
    S.push({ phase: 'd', i: 15, len: 0,    slice: null,    read: null,     out: 2, line: 21, caption: 'step past the # at index 14. i = 15.' });
    S.push({ phase: 'd', i: 15, len: 0,    slice: [15, 0], read: null,     out: 3, line: 22, caption: 'slice 0 bytes at i=15: the empty string. 0# round-trips back to an empty string.' });
    S.push({ phase: 'd', i: 15, len: 0,    slice: null,    read: null,     out: 3, line: 23, caption: 'i += 0, so the cursor stays at 15.' });
    S.push({ phase: 'd', i: 15, len: null, slice: null,    read: null,     out: 3, line: 25, caption: 'loop done, i = 15 = length. return neet, co#de, and the empty string, identical to the input.' });
    return S;
  }

  function render(s) {
    const W = 620, H = 200;
    const k = [];

    // title + decode readout
    k.push(svg('text', { x: 14, y: 20, style: T_TITLE + ';fill:var(--ink)' },
      s.phase === 'e' ? 'encode  list -> stream' : 'decode  stream -> list'));
    if (s.phase === 'd') {
      const lenTxt = s.len == null ? '-' : String(s.len);
      k.push(svg('text', { x: W - 14, y: 20, 'text-anchor': 'end', style: T_READ },
        'i = ' + s.i + '   len = ' + lenTxt));
    }

    // list region: in (encode) / out (decode)
    const boxY = 36, boxH = 24, boxW = 84, boxGap = 12, boxX0 = 52;
    k.push(svg('text', { x: 14, y: boxY + 16, style: T_LBL }, s.phase === 'e' ? 'in' : 'out'));
    const count = s.phase === 'e' ? 3 : s.out;
    for (let b = 0; b < 3; b++) {
      if (b >= count) break;
      const bx = boxX0 + b * (boxW + boxGap);
      const active = s.phase === 'e' ? (s.si === b) : (s.slice != null && b === s.out - 1);
      const col = s.phase === 'e' ? 'var(--accent)' : 'var(--ok)';
      const stroke = active ? col : 'var(--line)';
      k.push(svg('rect', { x: bx, y: boxY, width: boxW, height: boxH, rx: 6,
        style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + (active ? 2 : 1) }));
      k.push(svg('text', { x: bx + boxW / 2, y: boxY + boxH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: T_BOX + ';fill:' + (active ? col : 'var(--ink)') }, IN[b]));
    }

    // legend (offloads the color meaning)
    const leg = [['length header', 'var(--accent)'], ['payload', 'var(--ink)'], ['match', 'var(--ok)']];
    let lx = 14;
    leg.forEach(([txt, col]) => {
      k.push(svg('rect', { x: lx, y: 72, width: 12, height: 12, rx: 2, style: 'fill:none;stroke:' + col + ';stroke-width:2' }));
      k.push(svg('text', { x: lx + 18, y: 82, style: T_LBL }, txt));
      lx += txt.length * 7 + 42;
    });

    // stream cells
    for (let i = 0; i < N; i++) {
      const shown = s.phase === 'd' || i < s.emitted;
      if (!shown) continue;
      const kind = KIND[i];
      let stroke = 'var(--line)', sw = 1;
      let txt = kind === 'H' ? 'var(--accent)' : kind === 'D' ? 'var(--muted)' : 'var(--ink)';
      if (s.phase === 'e' && s.hot && i >= s.hot[0] && i <= s.hot[1]) {
        stroke = kind === 'H' ? 'var(--accent)' : kind === 'D' ? 'var(--muted)' : 'var(--ink)';
        sw = 2.5;
      }
      if (s.phase === 'd' && s.read && i >= s.read[0] && i <= s.read[1]) {
        stroke = 'var(--accent)'; sw = 2.5;
      }
      const inSlice = s.phase === 'd' && s.slice && s.slice[1] > 0 && i >= s.slice[0] && i < s.slice[0] + s.slice[1];
      if (inSlice) { stroke = 'var(--ok)'; txt = 'var(--ok)'; sw = 2.5; }

      const x = X0 + i * CELL_W;
      k.push(svg('rect', { x: x + 2, y: ROW_Y, width: CELL_W - 4, height: CELL_H, rx: 6,
        style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + sw }));
      k.push(svg('text', { x: x + CELL_W / 2, y: ROW_Y + CELL_H / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: T_CHAR + ';fill:' + txt }, CHARS[i]));
      k.push(svg('text', { x: x + CELL_W / 2, y: ROW_Y - 6, 'text-anchor': 'middle', style: T_IDX }, i));
    }

    // decode: zero-width slice marker for the empty string
    if (s.phase === 'd' && s.slice && s.slice[1] === 0) {
      const ex = posX(s.slice[0]);
      k.push(svg('line', { x1: ex, y1: ROW_Y, x2: ex, y2: ROW_Y + CELL_H, style: 'stroke:var(--ok);stroke-width:2.5' }));
      k.push(svg('text', { x: ex, y: ROW_Y - 6, 'text-anchor': 'middle', style: 'font:600 11px ui-monospace,monospace;fill:var(--ok)' }, '""'));
    }

    // decode: cursor i, arrow pointing up at the current byte
    if (s.phase === 'd') {
      const px = posX(s.i);
      const top = ROW_Y + CELL_H + 6;
      k.push(svg('polygon', { points: px + ',' + top + ' ' + (px - 6) + ',' + (top + 9) + ' ' + (px + 6) + ',' + (top + 9),
        style: 'fill:var(--accent)' }));
      k.push(svg('line', { x1: px, y1: top + 9, x2: px, y2: top + 24, style: 'stroke:var(--accent);stroke-width:1.5' }));
      k.push(svg('text', { x: px, y: top + 36, 'text-anchor': 'middle', style: T_PTR }, 'i'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, k);
  }

  return { states: buildStates(), render };
});
