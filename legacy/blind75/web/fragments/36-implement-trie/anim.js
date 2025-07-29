'use strict';

// Insert "app" then "apple" into a trie, then contrast search vs starts_with.
// The chain root -> a -> p -> p -> l -> e grows one node per letter; the is_word
// flag is drawn as an --ok ring. That ring is the whole lesson: search needs it,
// starts_with never reads it. Line numbers track the displayed Trie class.
registerAnim('p36-trie', (ctx) => {
  const LET = ['', 'a', 'p', 'p', 'l', 'e'];   // letter stored at each depth (0 = root)

  // run the two inserts and three queries, one snapshot per meaningful line
  function buildStates() {
    const states = [];
    let exist = [true, false, false, false, false, false];   // which depths exist
    let flag = [false, false, false, false, false, false];   // is_word per depth
    const push = (o) => states.push(Object.assign({ exist: exist.slice(), flag: flag.slice() }, o));

    // ---- insert("app") ----
    push({ op: 'insert', word: 'app', ci: -1, cur: 0, line: 19,
      caption: 'insert("app"): node starts at root, the empty prefix.' });
    push({ op: 'insert', word: 'app', ci: 0, cur: 0, target: 1, line: 21,
      caption: 'letter a indexes slot a of root. that slot is empty, no child yet.' });
    exist[1] = true;
    push({ op: 'insert', word: 'app', ci: 0, cur: 0, made: 1, line: 22,
      caption: 'slot empty, so make_unique allocates node a. the unique_ptr owns it.' });
    push({ op: 'insert', word: 'app', ci: 0, cur: 1, line: 23,
      caption: 'node = slot.get() steps into node a.' });
    exist[2] = true;
    push({ op: 'insert', word: 'app', ci: 1, cur: 2, made: 2, line: 22,
      caption: 'letter p: slot empty, create node p and step into it.' });
    exist[3] = true;
    push({ op: 'insert', word: 'app', ci: 2, cur: 3, made: 3, line: 22,
      caption: 'second p: slot empty again, create another node p and step in.' });
    flag[3] = true;
    push({ op: 'insert', word: 'app', ci: 2, cur: 3, line: 25,
      caption: 'letters consumed. set is_word on this node. "app" is now a stored word.' });

    // ---- insert("apple") ----
    push({ op: 'insert', word: 'apple', ci: -1, cur: 0, line: 19,
      caption: 'insert("apple"): node starts at root again.' });
    push({ op: 'insert', word: 'apple', ci: 0, cur: 1, line: 23,
      caption: 'letter a: slot a already holds a node. reuse it, no allocation, and step in.' });
    push({ op: 'insert', word: 'apple', ci: 1, cur: 2, line: 23,
      caption: 'p already exists too, walk straight down.' });
    push({ op: 'insert', word: 'apple', ci: 2, cur: 3, line: 23,
      caption: 'second p already exists, walk down to it. its is_word flag stays set.' });
    exist[4] = true;
    push({ op: 'insert', word: 'apple', ci: 3, cur: 4, made: 4, line: 22,
      caption: 'letter l is new: create node l and step in.' });
    exist[5] = true;
    push({ op: 'insert', word: 'apple', ci: 4, cur: 5, made: 5, line: 22,
      caption: 'letter e is new: create node e and step in.' });
    flag[5] = true;
    push({ op: 'insert', word: 'apple', ci: 4, cur: 5, line: 25,
      caption: 'mark is_word on node e. "apple" is stored, and "app" is still a word.' });

    // ---- search("app") -> true ----
    push({ op: 'search', word: 'app', ci: -1, cur: 0, line: 29,
      caption: 'search("app"): hand the word to walk, starting at root.' });
    push({ op: 'search', word: 'app', ci: 2, cur: 3, line: 12,
      caption: 'walk steps a -> p -> p, landing on the second node p.' });
    push({ op: 'search', word: 'app', ci: 2, cur: 3, line: 30, result: 'true',
      caption: 'node exists AND its is_word flag is set, so search returns true.' });

    // ---- starts_with("app") -> true ----
    push({ op: 'starts_with', word: 'app', ci: 2, cur: 3, line: 34, result: 'true',
      caption: 'starts_with("app"): walk lands on the same node p. it exists, so return true. the flag is never read.' });

    // ---- search("appl") -> false ----
    push({ op: 'search', word: 'appl', ci: -1, cur: 0, line: 29,
      caption: 'search("appl"): walk the four letters from root.' });
    push({ op: 'search', word: 'appl', ci: 3, cur: 4, line: 12,
      caption: 'walk steps a -> p -> p -> l, landing on node l.' });
    push({ op: 'search', word: 'appl', ci: 3, cur: 4, line: 30, result: 'false',
      caption: 'node l exists, but its is_word flag is false. "appl" was only a prefix, so search returns false.' });

    return states;
  }

  function render(s) {
    const W = 660, H = 196, cy = 112, r = 22, ring = 28;
    const CX = (d) => 62 + d * 104;
    const OPF = 'font:600 13px ui-monospace,monospace';
    const CHF = 'font:600 15px ui-monospace,monospace';
    const NDF = 'font:600 17px ui-monospace,monospace';
    const SM = 'font:10px ui-monospace,monospace';
    const k = [];

    // op label (left) and result (right)
    k.push(svg('text', { x: 14, y: 26, style: OPF + ';fill:var(--ink)' }, s.op + '("' + s.word + '")'));
    if (s.result) {
      const rc = s.result === 'true' ? 'var(--ok)' : 'var(--bad)';
      k.push(svg('text', { x: W - 14, y: 26, 'text-anchor': 'end', style: OPF + ';fill:' + rc }, '= ' + s.result));
    }
    // legend: the flag ring
    k.push(svg('circle', { cx: W / 2 - 46, cy: 22, r: 7, style: 'fill:none;stroke:var(--ok);stroke-width:2' }));
    k.push(svg('text', { x: W / 2 - 34, y: 26, style: SM + ';fill:var(--muted)' }, 'is_word flag'));

    // query letters above their nodes, current one highlighted
    for (let p = 1; p <= s.word.length; ++p) {
      const isCur = (p - 1) === s.ci, done = (p - 1) < s.ci;
      const col = isCur ? 'var(--accent)' : done ? 'var(--muted)' : 'var(--line)';
      k.push(svg('text', { x: CX(p), y: 66, 'text-anchor': 'middle', style: CHF + ';fill:' + col }, s.word[p - 1]));
      if (isCur) k.push(svg('line', { x1: CX(p) - 7, y1: 72, x2: CX(p) + 7, y2: 72, style: 'stroke:var(--accent);stroke-width:2' }));
    }

    // edges between existing consecutive nodes
    for (let d = 1; d <= 5; ++d) {
      if (s.exist[d] && s.exist[d - 1]) {
        k.push(svg('line', { x1: CX(d - 1) + r, y1: cy, x2: CX(d) - r, y2: cy, style: 'stroke:var(--muted);stroke-width:1.5' }));
      }
    }

    // nodes
    for (let d = 0; d <= 5; ++d) {
      const isCur = s.cur === d, resHere = s.result && isCur;
      if (!s.exist[d]) {
        if (s.target === d) {   // ghost the empty slot we are about to fill
          k.push(svg('circle', { cx: CX(d), cy, r, style: 'fill:none;stroke:var(--line);stroke-width:1.5;stroke-dasharray:4 4' }));
          k.push(svg('text', { x: CX(d), y: cy, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: SM + ';fill:var(--muted)' }, '?'));
        }
        continue;
      }
      let stroke = 'var(--line)', sw = 1.5;
      if (resHere) { stroke = s.result === 'true' ? 'var(--ok)' : 'var(--bad)'; sw = 3; }
      else if (isCur || s.made === d) { stroke = 'var(--accent)'; sw = 2.5; }
      if (s.flag[d]) k.push(svg('circle', { cx: CX(d), cy, r: ring, style: 'fill:none;stroke:var(--ok);stroke-width:2' }));
      k.push(svg('circle', { cx: CX(d), cy, r, style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + sw }));
      k.push(svg('text', { x: CX(d), y: cy, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: (d === 0 ? SM : NDF) + ';fill:' + (d === 0 ? 'var(--muted)' : 'var(--ink)') }, d === 0 ? 'root' : LET[d]));
    }

    // the walking pointer under the active node
    const px = CX(s.cur), top = cy + r;
    const pc = s.result ? (s.result === 'true' ? 'var(--ok)' : 'var(--bad)') : 'var(--accent)';
    k.push(svg('polygon', { points: px + ',' + (top + 4) + ' ' + (px - 5) + ',' + (top + 12) + ' ' + (px + 5) + ',' + (top + 12), style: 'fill:' + pc }));
    k.push(svg('line', { x1: px, y1: top + 12, x2: px, y2: top + 22, style: 'stroke:' + pc + ';stroke-width:1.5' }));
    k.push(svg('text', { x: px, y: top + 34, 'text-anchor': 'middle', style: SM + ';fill:' + pc }, 'node'));

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, k);
  }

  return { states: buildStates(), render };
});
