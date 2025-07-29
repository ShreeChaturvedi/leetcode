'use strict';

// One trie of {eat, ear, art} over a 3x3 grid. A single dfs walks cells only while
// the trie still holds the prefix: live cells shade --accent, dead prefixes flash
// --bad and prune, a completed word lights its path --ok and its terminal is erased
// from the trie. The breadcrumb is the live prefix. Faithful to code order
// up, down, left, right (lines 26-29 of the panel).
registerAnim('p38-grid', () => {
  const GRID = [
    ['e', 'a', 't'],
    ['a', 'r', 'z'],
    ['k', 't', 'q'],
  ];
  const C0 = 34, R0 = 52, CELL = 50;
  const cx = (c) => C0 + c * CELL, cy = (r) => R0 + r * CELL;

  // trie: node id -> incoming letter, position, children, terminal word
  const T = {
    root: { ch: '', x: 472, y: 52, term: null },
    e:    { ch: 'e', x: 404, y: 102, term: null },
    a1:   { ch: 'a', x: 592, y: 102, term: null },
    ea:   { ch: 'a', x: 404, y: 152, term: null },
    ar:   { ch: 'r', x: 592, y: 152, term: null },
    eat:  { ch: 't', x: 362, y: 202, term: 'eat' },
    ear:  { ch: 'r', x: 446, y: 202, term: 'ear' },
    art:  { ch: 't', x: 592, y: 202, term: 'art' },
  };
  const TRIE_EDGES = [
    ['root', 'e'], ['root', 'a1'], ['e', 'ea'],
    ['ea', 'eat'], ['ea', 'ear'], ['a1', 'ar'], ['ar', 'art'],
  ];
  const NR = 16, TERM_R = 20;

  const ALL = ['eat', 'ear', 'art'];
  const CELLTXT = 'font:600 19px ui-monospace,monospace';
  const NODETXT = 'font:600 15px ui-monospace,monospace';
  const CRUMB = 'font:600 15px ui-monospace,monospace';
  const LAB = 'font:600 11px ui-monospace,monospace';
  const LEG = 'font:11px ui-monospace,monospace';
  const FOUND = 'font:600 13px ui-monospace,monospace';

  // hand-authored to mirror the real dfs, one snapshot per teaching beat
  const states = [
    { line: 6, cur: null, path: [], ok: [], bad: null, tpath: ['root'], tstat: 'live', deadCh: null, active: ALL, found: [],
      caption: 'build one trie holding eat, ear, art. then run dfs from every grid cell against that single trie.' },
    { line: 20, cur: '0,2', path: [], ok: [], bad: '0,2', tpath: ['root'], tstat: 'dead', deadCh: 't', active: ALL, found: [],
      caption: 'the scan tries a walk at every cell. most letters start no word: cell (0,2) is t, root has no t child, prune at once.' },
    { line: 19, cur: '0,0', path: [], ok: [], bad: null, tpath: ['root', 'e'], tstat: 'live', deadCh: null, active: ALL, found: [],
      caption: 'cell (0,0) is e. root has an e child, so e is a live prefix, descend into it.' },
    { line: 25, cur: '0,0', path: ['0,0'], ok: [], bad: null, tpath: ['root', 'e'], tstat: 'live', deadCh: null, active: ALL, found: [],
      caption: 'mark (0,0) visited so this path cannot reuse the cell.' },
    { line: 27, cur: '1,0', path: ['0,0', '1,0'], ok: [], bad: null, tpath: ['root', 'e', 'ea'], tstat: 'live', deadCh: null, active: ALL, found: [],
      caption: "e's down neighbor is a. the e node has an a child, so prefix ea stays live. mark it and recurse." },
    { line: 20, cur: '2,0', path: ['0,0', '1,0'], ok: [], bad: '2,0', tpath: ['root', 'e', 'ea'], tstat: 'dead', deadCh: 'k', active: ALL, found: [],
      caption: 'from ea, the down neighbor k would spell eak. the ea node has no k child, dead prefix, prune this branch.' },
    { line: 22, cur: '1,1', path: ['0,0', '1,0', '1,1'], ok: ['0,0', '1,0', '1,1'], bad: null, tpath: ['root', 'e', 'ea', 'ear'], tstat: 'ok', deadCh: null, active: ALL, found: ['ear'],
      caption: "ea's right neighbor is r, and a word ends at this node: ear. push it to the answer." },
    { line: 23, cur: '1,1', path: ['0,0', '1,0', '1,1'], ok: ['0,0', '1,0', '1,1'], bad: null, tpath: ['root', 'e', 'ea', 'ear'], tstat: 'ok', deadCh: null, active: ['eat', 'art'], found: ['ear'],
      caption: 'clear ear in the trie, so no later path can report it a second time.' },
    { line: 30, cur: null, path: ['0,0'], ok: [], bad: null, tpath: ['root', 'e'], tstat: 'live', deadCh: null, active: ['eat', 'art'], found: ['ear'],
      caption: "ear's node has no children, so its other neighbors prune. backtrack, restoring each cell to its letter." },
    { line: 29, cur: '0,1', path: ['0,0', '0,1'], ok: [], bad: null, tpath: ['root', 'e', 'ea'], tstat: 'live', deadCh: null, active: ['eat', 'art'], found: ['ear'],
      caption: "back at e, its right neighbor is also a. same prefix ea, the same trie node as before." },
    { line: 21, cur: '1,1', path: ['0,0', '0,1', '1,1'], ok: [], bad: null, tpath: ['root', 'e', 'ea', 'ear'], tstat: 'dup', deadCh: null, active: ['eat', 'art'], found: ['ear'],
      caption: 'down is r, spelling ear a second way. but ear was cleared, so this check is false and ear is not added twice.' },
    { line: 22, cur: '0,2', path: ['0,0', '0,1', '0,2'], ok: ['0,0', '0,1', '0,2'], bad: null, tpath: ['root', 'e', 'ea', 'eat'], tstat: 'ok', deadCh: null, active: ['art'], found: ['ear', 'eat'],
      caption: "a's other branch is t, which finishes eat. push it and clear its terminal too." },
    { line: 30, cur: null, path: [], ok: [], bad: null, tpath: ['root'], tstat: 'live', deadCh: null, active: ['art'], found: ['ear', 'eat'],
      caption: 'the walk from (0,0) unwinds fully, restoring every cell. eat and ear are found and erased from the trie.' },
    { line: 19, cur: '0,1', path: ['0,1'], ok: [], bad: null, tpath: ['root', 'a1'], tstat: 'live', deadCh: null, active: ['art'], found: ['ear', 'eat'],
      caption: 'the scan reaches an a at (0,1). root has an a child too, from art, so a fresh walk is live here.' },
    { line: 27, cur: '1,1', path: ['0,1', '1,1'], ok: [], bad: null, tpath: ['root', 'a1', 'ar'], tstat: 'live', deadCh: null, active: ['art'], found: ['ear', 'eat'],
      caption: "down is r, so ar is live. this a's e and t neighbors spell ae and at, both prune." },
    { line: 22, cur: '2,1', path: ['0,1', '1,1', '2,1'], ok: ['0,1', '1,1', '2,1'], bad: null, tpath: ['root', 'a1', 'ar', 'art'], tstat: 'ok', deadCh: null, active: [], found: ['ear', 'eat', 'art'],
      caption: 't finishes art, the last unfound word. push it and clear its terminal. every word is now collected.' },
    { line: 30, cur: null, path: [], ok: [], bad: null, tpath: ['root'], tstat: 'live', deadCh: null, active: [], found: ['ear', 'eat', 'art'],
      caption: 'backtrack out. the answer holds eat, ear, art, and every terminal in the trie is now cleared.' },
  ];

  const tint = (v) => 'color-mix(in srgb, ' + v + ' 13%, var(--panel))';

  function render(s) {
    const W = 660, H = 296;
    const out = [];
    const tip = s.tpath[s.tpath.length - 1];
    const onPath = (id) => s.tpath.indexOf(id) !== -1;
    const pathCol = s.tstat === 'ok' ? 'var(--ok)' : 'var(--accent)';

    // section labels
    out.push(svg('text', { x: C0, y: 42, style: LAB + ';fill:var(--muted)' }, 'grid'));
    out.push(svg('text', { x: T.root.x, y: 28, 'text-anchor': 'middle', style: LAB + ';fill:var(--muted)' }, 'trie of the words'));

    // legend, top-right
    const legend = [['on path', 'var(--accent)'], ['word found', 'var(--ok)'], ['pruned', 'var(--bad)']];
    let lx = 316;
    legend.forEach(([txt, col]) => {
      out.push(svg('rect', { x: lx, y: 38, width: 13, height: 13, rx: 3, style: 'fill:' + tint(col) + ';stroke:' + col + ';stroke-width:1.6' }));
      out.push(svg('text', { x: lx + 18, y: 48, style: LEG + ';fill:var(--muted)' }, txt));
      lx += txt.length * 6.4 + 40;
    });

    // grid cells
    for (let r = 0; r < 3; ++r) {
      for (let c = 0; c < 3; ++c) {
        const key = r + ',' + c;
        let stroke = 'var(--line)', fill = 'var(--panel)', tcol = 'var(--ink)', w = 1.2;
        if (s.bad === key) { stroke = 'var(--bad)'; fill = tint('var(--bad)'); tcol = 'var(--bad)'; w = 2.4; }
        else if (s.ok.indexOf(key) !== -1) { stroke = 'var(--ok)'; fill = tint('var(--ok)'); tcol = 'var(--ok)'; w = 2.4; }
        else if (s.cur === key) { stroke = 'var(--accent)'; fill = tint('var(--accent)'); tcol = 'var(--accent)'; w = 3; }
        else if (s.path.indexOf(key) !== -1) { stroke = 'var(--accent)'; tcol = 'var(--accent)'; w = 2; }
        out.push(svg('rect', { x: cx(c), y: cy(r), width: CELL - 6, height: CELL - 6, rx: 6, style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + w }));
        out.push(svg('text', { x: cx(c) + (CELL - 6) / 2, y: cy(r) + (CELL - 6) / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: CELLTXT + ';fill:' + tcol }, GRID[r][c]));
      }
    }

    // trie edges
    TRIE_EDGES.forEach(([p, c]) => {
      const active = onPath(p) && onPath(c);
      const col = active ? (c === tip && s.tstat === 'dup' ? 'var(--muted)' : pathCol) : 'var(--line)';
      out.push(svg('line', { x1: T[p].x, y1: T[p].y, x2: T[c].x, y2: T[c].y, style: 'stroke:' + col + ';stroke-width:' + (active ? 2.4 : 1.4) }));
    });

    // trie nodes
    Object.keys(T).forEach((id) => {
      const n = T[id];
      const op = onPath(id);
      const isTip = id === tip;
      let nodeCol = op ? (isTip && s.tstat === 'dup' ? 'var(--muted)' : pathCol) : 'var(--line)';
      const cleared = n.term && s.active.indexOf(n.term) === -1;
      // terminal ring
      if (n.term) {
        let ringCol = 'var(--muted)', dash = '', rw = 1.4;
        if (isTip && s.tstat === 'ok') { ringCol = 'var(--ok)'; rw = 2.6; }
        else if (!cleared) { ringCol = op ? nodeCol : 'var(--muted)'; rw = op ? 2 : 1.4; }
        else { ringCol = 'var(--muted)'; dash = 'stroke-dasharray:2 3'; rw = 1.2; }
        out.push(svg('circle', { cx: n.x, cy: n.y, r: TERM_R, style: 'fill:none;stroke:' + ringCol + ';stroke-width:' + rw + ';' + dash }));
      }
      if (id === 'root') {
        out.push(svg('circle', { cx: n.x, cy: n.y, r: 7, style: 'fill:var(--panel);stroke:' + (op ? pathCol : 'var(--muted)') + ';stroke-width:2' }));
        return;
      }
      const txtCol = op ? nodeCol : (cleared ? 'var(--muted)' : 'var(--ink)');
      out.push(svg('circle', { cx: n.x, cy: n.y, r: NR, style: 'fill:var(--panel);stroke:' + nodeCol + ';stroke-width:' + (op ? (isTip ? 3 : 2.4) : 1.4) }));
      out.push(svg('text', { x: n.x, y: n.y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: NODETXT + ';fill:' + txtCol }, n.ch));
    });

    // breadcrumb: the live prefix
    out.push(svg('text', { x: C0, y: 242, style: LAB + ';fill:var(--muted)' }, 'prefix'));
    const crumbs = [];
    s.tpath.forEach((id) => {
      if (id === 'root') return;
      const isLast = id === tip;
      let col = s.tstat === 'ok' ? 'var(--ok)' : 'var(--accent)';
      if (isLast && s.tstat === 'dup') col = 'var(--muted)';
      crumbs.push({ ch: T[id].ch, col, dashed: isLast && s.tstat === 'dup' });
    });
    if (s.deadCh) crumbs.push({ ch: s.deadCh, col: 'var(--bad)', dashed: true });
    let bx = 84;
    if (crumbs.length === 0) {
      out.push(svg('text', { x: bx, y: 240, 'dominant-baseline': 'central', style: LEG + ';fill:var(--muted)' }, '(empty)'));
    }
    crumbs.forEach((cr, i) => {
      if (i > 0) out.push(svg('text', { x: bx - 6, y: 240, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: LEG + ';fill:var(--muted)' }, '›'));
      out.push(svg('rect', { x: bx, y: 229, width: 24, height: 22, rx: 4, style: 'fill:' + tint(cr.col) + ';stroke:' + cr.col + ';stroke-width:1.6' + (cr.dashed ? ';stroke-dasharray:2 2' : '') }));
      out.push(svg('text', { x: bx + 12, y: 241, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: CRUMB + ';fill:' + cr.col }, cr.ch));
      bx += 32;
    });

    // found list
    out.push(svg('text', { x: C0, y: 274, style: LAB + ';fill:var(--muted)' }, 'found'));
    if (s.found.length === 0) {
      out.push(svg('text', { x: 84, y: 272, 'dominant-baseline': 'central', style: LEG + ';fill:var(--muted)' }, '(none yet)'));
    } else {
      out.push(svg('text', { x: 84, y: 272, 'dominant-baseline': 'central', style: FOUND + ';fill:var(--ok)' }, s.found.join(',  ')));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, out);
  }

  return { states, render };
});
