'use strict';

registerAnim('p04-buckets', (ctx) => {
  const LBL = 'font:10px ui-monospace,monospace;letter-spacing:.08em;fill:var(--muted)';
  const VAL = 'font:13px ui-monospace,monospace;';
  const SUB = 'font:11px ui-monospace,monospace;';

  const sortedKey = (w) => w.split('').sort().join('');
  const chipW = (w) => 16 + Math.max(w.length, 1) * 8;

  // run the real algorithm instrumented, one word routed per state
  function buildStates(words) {
    const states = [];
    const order = [];             // bucket keys in first-seen order
    const groups = new Map();     // key -> words routed so far
    const snap = (extra) => states.push(Object.assign({
      words: words.slice(),
      buckets: order.map(k => ({ key: k, words: groups.get(k).slice() })),
    }, extra));
    snap({ i: -1, line: 5, caption: 'sort each word into a canonical key, one bucket per key. walk left to right' });
    words.forEach((w, i) => {
      const key = sortedKey(w);
      const isNew = !groups.has(key);
      if (isNew) { groups.set(key, []); order.push(key); }
      groups.get(key).push(w);
      snap({
        i, key, line: 8,
        caption: 'sort "' + w + '" -> "' + key + '". ' + (isNew
          ? 'no bucket "' + key + '" yet, open one, push "' + w + '"'
          : 'bucket "' + key + '" exists, append "' + w + '"'),
      });
    });
    snap({
      i: words.length, done: true, line: 14,
      caption: 'done. each bucket is one anagram group, return ' + order.length +
        (order.length === 1 ? ' group' : ' groups'),
    });
    // layout hints so every state in a run renders at the same size
    const nb = Math.max(order.length, 1);
    let maxg = 1;
    for (const k of order) maxg = Math.max(maxg, groups.get(k).length);
    for (const s of states) { s.nb = nb; s.maxg = maxg; }
    return states;
  }

  // pure full repaint from one state
  function render(s) {
    const kids = [];

    // input row
    kids.push(svg('text', { x: 10, y: 12, style: LBL }, 'strs'));
    let x = 10;
    s.words.forEach((w, idx) => {
      const wpx = chipW(w);
      const cur = !s.done && idx === s.i;
      const spent = s.done || idx < s.i;
      const stroke = cur ? 'var(--accent)' : 'var(--line)';
      const ink = cur ? 'var(--accent)' : spent ? 'var(--muted)' : 'var(--ink)';
      kids.push(svg('rect', {
        x, y: 20, width: wpx, height: 26, rx: 13,
        style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + (cur ? 2 : 1),
      }));
      kids.push(svg('text', {
        x: x + wpx / 2, y: 34, 'text-anchor': 'middle', 'dominant-baseline': 'middle',
        style: VAL + 'fill:' + ink,
      }, w));
      x += wpx + 8;
    });
    const wordsW = x + 2;

    // key computation line
    if (s.done) {
      kids.push(svg('text', {
        x: 10, y: 74, style: 'font:600 13px ui-monospace,monospace;fill:var(--ok)',
      }, 'return ' + s.nb + (s.nb === 1 ? ' group' : ' groups')));
    } else if (s.i >= 0) {
      kids.push(svg('text', {
        x: 10, y: 74, style: 'font:600 12px ui-monospace,monospace;fill:var(--accent)',
      }, 'sort("' + s.words[s.i] + '") = "' + s.key + '"'));
    } else {
      kids.push(svg('text', { x: 10, y: 74, style: SUB + 'fill:var(--muted)' },
        'key = word with its letters sorted'));
    }

    // buckets
    kids.push(svg('text', { x: 10, y: 96, style: LBL }, 'buckets: key -> group'));
    const bw = Math.max(64, Math.max(...s.words.map(chipW)) + 16);
    const y0 = 104;
    const bh = 30 + s.maxg * 30;
    if (s.buckets.length === 0) {
      kids.push(svg('text', { x: 10, y: y0 + 20, style: SUB + 'fill:var(--muted)' }, 'no buckets yet'));
    }
    s.buckets.forEach((b, bi) => {
      const bx = 10 + bi * (bw + 12);
      const dest = !s.done && b.key === s.key;
      const stroke = dest ? 'var(--accent)' : s.done ? 'var(--ok)' : 'var(--line)';
      kids.push(svg('rect', {
        x: bx, y: y0, width: bw, height: bh, rx: 6,
        style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + (dest ? 2 : 1),
      }));
      kids.push(svg('text', {
        x: bx + bw / 2, y: y0 + 17, 'text-anchor': 'middle',
        style: SUB + 'fill:' + (dest ? 'var(--accent)' : s.done ? 'var(--ok)' : 'var(--muted)'),
      }, '"' + b.key + '"'));
      b.words.forEach((w, wi) => {
        const cy = y0 + 26 + wi * 30;
        const fresh = dest && wi === b.words.length - 1;   // the word just routed here
        kids.push(svg('rect', {
          x: bx + 8, y: cy, width: bw - 16, height: 24, rx: 12,
          style: 'fill:var(--bg);stroke:' + (fresh ? 'var(--accent)' : 'var(--line)') +
            ';stroke-width:' + (fresh ? 2 : 1),
        }));
        kids.push(svg('text', {
          x: bx + bw / 2, y: cy + 13, 'text-anchor': 'middle', 'dominant-baseline': 'middle',
          style: VAL + 'fill:' + (fresh ? 'var(--accent)' : 'var(--ink)'),
        }, w));
      });
    });

    const W = Math.max(340, wordsW, 10 + s.nb * (bw + 12) + 10);
    const H = y0 + bh + 14;
    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  const input = h('input', {
    class: 'mini', type: 'text', value: 'eat,tea,tan,ate,nat,bat',
    'aria-label': 'word list', style: 'width:200px',
  });
  const apply = () => {
    const words = input.value.split(',').map(t => t.trim().toLowerCase())
      .filter(w => /^[a-z]{1,6}$/.test(w)).slice(0, 8);
    if (words.length) ctx.reset(buildStates(words));
  };
  input.addEventListener('keydown', (e) => { if (e.key === 'Enter') apply(); });
  const FAMS = [
    ['pat', 'tap', 'apt'], ['dog', 'god'], ['act', 'cat', 'tac'],
    ['ear', 'are', 'era'], ['stop', 'pots', 'tops'], ['on', 'no'],
  ];
  const controls = h('div', { style: 'display:flex;gap:6px;align-items:center;flex-wrap:wrap' },
    input,
    h('button', { class: 'mini', type: 'button', onclick: apply }, 'run'),
    h('button', {
      class: 'mini', type: 'button',
      onclick: () => {
        const words = FAMS.slice().sort(() => Math.random() - 0.5).slice(0, 3)
          .flatMap(f => f.slice(0, 1 + Math.floor(Math.random() * f.length)))
          .sort(() => Math.random() - 0.5).slice(0, 8);
        input.value = words.join(',');
        apply();
      },
    }, 'randomize'));

  return { states: buildStates(['eat', 'tea', 'tan', 'ate', 'nat', 'bat']), render, controls };
});
