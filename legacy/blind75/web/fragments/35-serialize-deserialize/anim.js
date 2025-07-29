'use strict';

// Two phases over one tree [1,2,3,null,null,4,5]. Phase 1 walks the tree in
// preorder and appends each value or a "#" to a visible token strip. Phase 2
// replays that exact strip through ONE shared cursor (--accent), rebuilding the
// tree node by node. The strip is the artifact that survives between phases:
// deserialize never sees the tree, only the tokens serialize left behind.
registerAnim('p35-serde', (ctx) => {
  const TREE = {
    1: { val: 1, l: 2, r: 3 },
    2: { val: 2, l: null, r: null },
    3: { val: 3, l: 4, r: 5 },
    4: { val: 4, l: null, r: null },
    5: { val: 5, l: null, r: null },
  };
  const ROOT = 1;
  const ALL = [1, 2, 3, 4, 5];

  // layout: x from inorder index, y from depth
  const X0 = 74, XSTEP = 122, Y0 = 54, YSTEP = 62;
  const pos = {};
  let col = 0;
  (function layout(id, d) {
    if (id == null) return;
    layout(TREE[id].l, d + 1);
    pos[id] = { x: X0 + col * XSTEP, y: Y0 + d * YSTEP };
    col += 1;
    layout(TREE[id].r, d + 1);
  })(ROOT, 0);

  const VAL = 'font:600 17px ui-monospace,monospace';
  const TOK = 'font:600 16px ui-monospace,monospace';
  const STUB = 'font:600 15px ui-monospace,monospace';
  const LAB = 'font:600 11px ui-monospace,monospace';
  const LEG = 'font:11px ui-monospace,monospace';
  const PHASE = 'font:700 13px ui-monospace,monospace';
  const PTR = 'font:700 11px ui-monospace,monospace';
  const NUL = 'font:italic 12px ui-monospace,monospace';
  const sideName = (s) => (s === 'l' ? 'left' : 'right');

  // run the real serialize + deserialize, one snapshot per meaningful step
  function buildStates() {
    const states = [];

    // ---- phase 1: serialize (preorder append) ----
    let tokens = [];
    states.push({
      phase: 'ser', line: 3, tokens: [], built: ALL.slice(), resolved: [], active: null, activeNull: null, cursor: null,
      caption: 'serialize is a preorder walk. visit a node, append its value, then recurse into the left subtree, then the right.',
    });
    (function ser(id, parent, side) {
      if (id == null) {
        tokens.push('#');
        states.push({
          phase: 'ser', line: 5, tokens: tokens.slice(), built: ALL.slice(), resolved: [], active: null, activeNull: { parent, side }, cursor: null,
          caption: 'node ' + parent + "'s " + sideName(side) + ' child is null, so append "#" and a space. the marker records the missing branch.',
        });
        return;
      }
      tokens.push(String(TREE[id].val));
      states.push({
        phase: 'ser', line: 8, tokens: tokens.slice(), built: ALL.slice(), resolved: [], active: id, activeNull: null, cursor: null,
        caption: 'visit node ' + id + ', append its value ' + id + ' and a space to the output string.',
      });
      ser(TREE[id].l, id, 'l');
      ser(TREE[id].r, id, 'r');
    })(ROOT, null, null);

    // ---- transition ----
    states.push({
      phase: 'trans', line: 14, tokens: tokens.slice(), built: [], resolved: [], active: null, activeNull: null, cursor: null,
      caption: 'serialize produced these ' + tokens.length + ' tokens. deserialize replays them left to right through one shared cursor pos, passed by reference, starting at 0.',
    });

    // ---- phase 2: deserialize (consume through one shared cursor) ----
    const full = tokens.slice();
    let built = [];
    let resolved = [];
    let posc = 0;
    (function des(parent, side) {
      const k = posc;
      const t = full[k];
      posc += 1;
      if (t === '#') {
        resolved = resolved.concat([{ parent, side }]);
        const last = k === full.length - 1;
        states.push({
          phase: 'des', line: 15, tokens: full, built: built.slice(), resolved: resolved.slice(), active: null, activeNull: { parent, side }, cursor: k,
          caption: 'cursor takes tok[' + k + '] = "#", pos advances to ' + (k + 1) + '. "#" means build nothing, so node ' + parent + "'s " + sideName(side) + ' child stays null.' + (last ? ' the tree is fully rebuilt.' : ''),
        });
        return null;
      }
      const id = Number(t);
      built = built.concat([id]);
      states.push({
        phase: 'des', line: 15, tokens: full, built: built.slice(), resolved: resolved.slice(), active: id, activeNull: null, cursor: k,
        caption: 'cursor takes tok[' + k + '] = "' + t + '", pos advances to ' + (k + 1) + '. build node ' + id + (parent == null ? ' as the root.' : ', linked as node ' + parent + "'s " + sideName(side) + ' child.'),
      });
      des(id, 'l');
      des(id, 'r');
      return id;
    })(null, null);

    return states;
  }

  function render(s) {
    const W = 660, H = 322, R = 20, SR = 13, SW = 28, SDY = 38;
    const out = [];
    const builtSet = new Set(s.built || []);
    const activeNull = s.activeNull;

    // phase banner + compact legend
    const desPhase = s.phase !== 'ser';
    const banner = desPhase ? 'phase 2 of 2   deserialize: string -> tree' : 'phase 1 of 2   serialize: tree -> string';
    out.push(svg('text', { x: 14, y: 20, style: PHASE + ';fill:var(--accent)' }, banner));
    out.push(svg('circle', { cx: 474, cy: 16, r: 6, style: 'fill:var(--panel);stroke:var(--ok);stroke-width:2.4' }));
    out.push(svg('text', { x: 486, y: 20, style: LEG + ';fill:var(--muted)' }, 'built'));
    out.push(svg('circle', { cx: 556, cy: 16, r: 6, style: 'fill:none;stroke:var(--muted);stroke-width:1.6;stroke-dasharray:2 2' }));
    out.push(svg('text', { x: 568, y: 20, style: LEG + ';fill:var(--muted)' }, 'null #'));

    // real tree edges, drawn when both endpoints exist
    ALL.forEach((p) => {
      ['l', 'r'].forEach((side) => {
        const c = TREE[p][side];
        if (c == null || !builtSet.has(p) || !builtSet.has(c)) return;
        const col2 = s.active === c ? 'var(--accent)' : (s.phase === 'ser' ? 'var(--line)' : 'var(--ok)');
        const w = s.active === c ? 3 : 2;
        out.push(svg('line', { x1: pos[p].x, y1: pos[p].y, x2: pos[c].x, y2: pos[c].y, style: 'stroke:' + col2 + ';stroke-width:' + w }));
      });
    });

    // null-child stubs: only the active one during serialize, all resolved ones during deserialize
    const stubs = s.phase === 'ser' ? (activeNull ? [activeNull] : []) : (s.resolved || []);
    stubs.forEach((st) => {
      const p = pos[st.parent];
      const sx = p.x + (st.side === 'l' ? -SW : SW);
      const sy = p.y + SDY;
      const isActive = activeNull && activeNull.parent === st.parent && activeNull.side === st.side;
      const col2 = isActive ? 'var(--accent)' : 'var(--muted)';
      out.push(svg('line', { x1: p.x, y1: p.y, x2: sx, y2: sy, style: 'stroke:' + col2 + ';stroke-width:' + (isActive ? 2 : 1.2) + ';stroke-dasharray:3 3' }));
      out.push(svg('circle', { cx: sx, cy: sy, r: SR, style: 'fill:var(--panel);stroke:' + col2 + ';stroke-width:' + (isActive ? 2.4 : 1.4) + ';stroke-dasharray:3 3' }));
      out.push(svg('text', { x: sx, y: sy, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: STUB + ';fill:' + col2 }, '#'));
    });

    // tree nodes on top
    (s.built || []).forEach((id) => {
      const p = pos[id];
      const isActive = s.active === id;
      const stroke = isActive ? 'var(--accent)' : (s.phase === 'ser' ? 'var(--line)' : 'var(--ok)');
      const tcol = isActive ? 'var(--accent)' : 'var(--ink)';
      out.push(svg('circle', { cx: p.x, cy: p.y, r: R, style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + (isActive ? 3 : 2) }));
      out.push(svg('text', { x: p.x, y: p.y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + tcol }, id));
    });

    // ---- token strip ----
    const xStrip = 100, yStrip = 252, cellW = 36, cellH = 32, gap = 5;
    const cyc = yStrip + cellH / 2;
    out.push(svg('text', { x: 14, y: cyc, 'dominant-baseline': 'central', style: LAB + ';fill:var(--muted)' }, s.phase === 'ser' ? 'output' : 'tokens'));
    const toks = s.tokens || [];
    if (toks.length === 0) {
      out.push(svg('text', { x: xStrip + 4, y: cyc, 'dominant-baseline': 'central', style: NUL + ';fill:var(--muted)' }, 'empty'));
    }
    toks.forEach((t, i) => {
      const cx = xStrip + i * (cellW + gap);
      let stroke = 'var(--line)', tcol = 'var(--ink)', w = 1.6;
      if (s.phase === 'ser') {
        if (i === toks.length - 1) { stroke = 'var(--accent)'; tcol = 'var(--accent)'; w = 2.4; }
      } else if (s.phase === 'des') {
        if (i < s.cursor) { stroke = 'var(--ok)'; tcol = 'var(--ok)'; w = 1.6; }
        else if (i === s.cursor) { stroke = 'var(--accent)'; tcol = 'var(--accent)'; w = 2.6; }
        else { stroke = 'var(--line)'; tcol = 'var(--muted)'; w = 1.4; }
      } else {
        stroke = 'var(--line)'; tcol = 'var(--muted)'; w = 1.4;
      }
      out.push(svg('rect', { x: cx, y: yStrip, width: cellW, height: cellH, rx: 6, style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + w }));
      out.push(svg('text', { x: cx + cellW / 2, y: cyc, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: TOK + ';fill:' + tcol }, t));
    });

    // shared cursor pointer under the active token (deserialize)
    if (s.phase === 'des' && s.cursor != null) {
      const cx = xStrip + s.cursor * (cellW + gap) + cellW / 2;
      const ty = yStrip + cellH + 4;
      out.push(svg('polygon', { points: cx + ',' + ty + ' ' + (cx - 6) + ',' + (ty + 9) + ' ' + (cx + 6) + ',' + (ty + 9), style: 'fill:var(--accent)' }));
      out.push(svg('text', { x: cx, y: ty + 22, 'text-anchor': 'middle', style: PTR + ';fill:var(--accent)' }, 'cursor'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, out);
  }

  return { states: buildStates(), render };
});
