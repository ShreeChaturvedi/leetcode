'use strict';

// Trie holding "bad", "dad", "mad". Search ".ad": a dot at the root fans across all
// three children at once (accent), the surviving branches reach word ends (ok), and
// the first true short-circuits up. Then "b..": one concrete letter walks a single
// branch, and each following dot fans across that node's lone child.
registerAnim('p37-dot', (ctx) => {
  const R = 20;                 // node radius
  // trie layout: root over three branches, each b/d/m -> a -> d(word end)
  const NODES = {
    root: { x: 330, y: 80,  label: 'root', word: false, parent: null },
    b:    { x: 130, y: 152, label: 'b',    word: false, parent: 'root' },
    d:    { x: 330, y: 152, label: 'd',    word: false, parent: 'root' },
    m:    { x: 530, y: 152, label: 'm',    word: false, parent: 'root' },
    ba:   { x: 130, y: 224, label: 'a',    word: false, parent: 'b' },
    da:   { x: 330, y: 224, label: 'a',    word: false, parent: 'd' },
    ma:   { x: 530, y: 224, label: 'a',    word: false, parent: 'm' },
    bad:  { x: 130, y: 296, label: 'd',    word: true,  parent: 'ba' },
    dad:  { x: 330, y: 296, label: 'd',    word: true,  parent: 'da' },
    mad:  { x: 530, y: 296, label: 'd',    word: true,  parent: 'ma' },
  };
  const DSUB = ['d', 'da', 'dad'];
  const MSUB = ['m', 'ma', 'mad'];
  const OFF = DSUB.concat(MSUB);          // d and m subtrees, dimmed during "b.."

  // hand-built to mirror the dfs decisions. focus = current frontier (accent),
  // ok = word end reached / matched (ok), dim = branch never visited (muted).
  const states = [
    // ---- search(".ad") ----
    { q: '.ad', qi: 0, focus: ['root'], line: 3,
      caption: "search('.ad') enters the dfs at the root, i at index 0." },
    { q: '.ad', qi: 0, focus: ['root'], line: 4,
      caption: 'the root is a real node, not null.' },
    { q: '.ad', qi: 0, focus: ['root'], line: 7,
      caption: "i is 0, not past the end of '.ad' yet." },
    { q: '.ad', qi: 0, focus: ['root'], line: 10,
      caption: 'w[0] is a dot, so every child must be tried.' },
    { q: '.ad', qi: 0, focus: ['b', 'd', 'm'], line: 11,
      caption: 'the dot fans across all three children b, d and m at once.' },
    { q: '.ad', qi: 1, focus: ['ba', 'da', 'ma'], line: 18,
      caption: "at i=1 the char is 'a', each branch steps into its 'a' node." },
    { q: '.ad', qi: 2, focus: ['bad', 'dad', 'mad'], line: 18,
      caption: "at i=2 the char is 'd', each branch steps into its 'd' node." },
    { q: '.ad', qi: 3, focus: ['bad', 'dad', 'mad'], line: 7,
      caption: "i reaches 3, the end of '.ad', on every branch." },
    { q: '.ad', qi: 3, ok: ['bad', 'dad', 'mad'], line: 8,
      caption: "each 'd' node is a word end, so every branch returns true." },
    { q: '.ad', qi: 3,
      ok: ['root', 'b', 'd', 'm', 'ba', 'da', 'ma', 'bad', 'dad', 'mad'], line: 13,
      caption: "the first true short-circuits back up. '.ad' matches bad, dad and mad." },
    // ---- search("b..") ----
    { q: 'b..', qi: 0, focus: ['root'], line: 3,
      caption: "now search('b..'), a concrete letter then two dots, back at the root." },
    { q: 'b..', qi: 0, focus: ['root'], line: 10,
      caption: "w[0] is 'b', not a dot." },
    { q: 'b..', qi: 1, focus: ['b'], dim: OFF, line: 18,
      caption: 'step into the b child only, d and m are never visited.' },
    { q: 'b..', qi: 1, focus: ['b'], dim: OFF, line: 10,
      caption: 'at i=1 the char is a dot.' },
    { q: 'b..', qi: 1, focus: ['ba'], dim: OFF, line: 11,
      caption: "the dot fans across b's children, and b has only 'a'." },
    { q: 'b..', qi: 2, focus: ['bad'], dim: OFF, line: 11,
      caption: "at i=2 another dot fans across the 'a' node's lone child 'd'." },
    { q: 'b..', qi: 3, focus: ['bad'], dim: OFF, line: 7,
      caption: "i reaches 3, the end of 'b..'." },
    { q: 'b..', qi: 3, ok: ['bad'], dim: OFF, line: 8,
      caption: "the 'd' node is a word end, so it returns true." },
    { q: 'b..', qi: 3, ok: ['root', 'b', 'ba', 'bad'], dim: OFF, line: 13,
      caption: "true short-circuits up. 'b..' matches bad." },
  ];

  const classOf = (id, s) =>
    (s.ok || []).includes(id) ? 'ok'
      : (s.focus || []).includes(id) ? 'focus'
        : (s.dim || []).includes(id) ? 'dim' : 'idle';
  const strokeOf = (k) => k === 'ok' ? 'var(--ok)' : k === 'focus' ? 'var(--accent)' : 'var(--line)';

  function render(s) {
    const W = 660, H = 336;
    const kids = [];

    // ----- query row -----
    const q = s.q, qx0 = 100, qy = 12, cw = 30, bw = 26, bh = 26;
    kids.push(svg('text', { x: 20, y: qy + 18, style: 'font:600 13px ui-monospace,monospace;fill:var(--muted)' }, 'search'));
    for (let j = 0; j < q.length; ++j) {
      const on = s.qi === j;
      kids.push(svg('rect', { x: qx0 + j * cw, y: qy, width: bw, height: bh, rx: 5,
        style: 'fill:var(--panel);stroke:' + (on ? 'var(--accent)' : 'var(--line)') + ';stroke-width:' + (on ? 2 : 1) }));
      kids.push(svg('text', { x: qx0 + j * cw + bw / 2, y: qy + bh / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: 'font:600 16px ui-monospace,monospace;fill:' + (on ? 'var(--accent)' : 'var(--ink)') }, q[j]));
    }
    if (s.qi != null && s.qi >= q.length) {
      kids.push(svg('text', { x: qx0 + q.length * cw + 6, y: qy + bh / 2, 'dominant-baseline': 'central',
        style: 'font:italic 12px ui-monospace,monospace;fill:var(--ok)' }, 'end'));
    }

    // ----- legend -----
    const leg = [['trying', 'var(--accent)', false], ['match', 'var(--ok)', false], ['word end', 'var(--muted)', true]];
    let lx = 400;
    leg.forEach(([t, c, dash]) => {
      kids.push(svg('circle', { cx: lx, cy: qy + 13, r: 6,
        style: 'fill:none;stroke:' + c + ';stroke-width:1.8' + (dash ? ';stroke-dasharray:2 2' : '') }));
      kids.push(svg('text', { x: lx + 11, y: qy + 17, style: 'font:11px ui-monospace,monospace;fill:var(--muted)' }, t));
      lx += t === 'trying' ? 78 : 66;
    });

    // ----- edges (parent -> child), colored by the child's class -----
    for (const id in NODES) {
      const nd = NODES[id];
      if (!nd.parent) continue;
      const p = NODES[nd.parent];
      const k = classOf(id, s);
      const strong = k === 'ok' || k === 'focus';
      const op = k === 'dim' ? 0.28 : 1;
      const pr = nd.parent === 'root' ? 13 : R;
      kids.push(svg('line', { x1: p.x, y1: p.y + pr, x2: nd.x, y2: nd.y - R,
        style: 'stroke:' + strokeOf(k) + ';stroke-width:' + (strong ? 2.5 : 1.5) + ';opacity:' + op }));
    }

    // ----- nodes -----
    for (const id in NODES) {
      const nd = NODES[id];
      const k = classOf(id, s);
      const op = k === 'dim' ? 0.28 : 1;
      const isRoot = id === 'root';
      const rr = isRoot ? 13 : R;
      if (nd.word) {   // outer ring marks a word end, solid+ok when matched
        kids.push(svg('circle', { cx: nd.x, cy: nd.y, r: R + 4,
          style: 'fill:none;stroke:' + (k === 'ok' ? 'var(--ok)' : 'var(--muted)')
            + ';stroke-width:1.6;opacity:' + op + (k === 'ok' ? '' : ';stroke-dasharray:2 2') }));
      }
      kids.push(svg('circle', { cx: nd.x, cy: nd.y, r: rr,
        style: 'fill:var(--panel);stroke:' + strokeOf(k) + ';stroke-width:' + (k === 'ok' || k === 'focus' ? 2.5 : 1.5) + ';opacity:' + op }));
      if (!isRoot) {
        kids.push(svg('text', { x: nd.x, y: nd.y, 'text-anchor': 'middle', 'dominant-baseline': 'central',
          style: 'font:600 18px ui-monospace,monospace;opacity:' + op
            + ';fill:' + (k === 'ok' ? 'var(--ok)' : k === 'focus' ? 'var(--accent)' : 'var(--ink)') }, nd.label));
      }
    }
    kids.push(svg('text', { x: NODES.root.x, y: NODES.root.y - 22, 'text-anchor': 'middle',
      style: 'font:600 11px ui-monospace,monospace;fill:var(--muted)' }, 'root'));

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states, render };
});
