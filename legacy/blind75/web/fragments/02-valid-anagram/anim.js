'use strict';

registerAnim('p02-counts', (ctx) => {
  const CH = 15;      // per-char spacing in the string rows
  const COL = 42;     // histogram column width
  const BARW = 24;    // bar width inside a column
  const BASE = 118;   // histogram baseline y
  const LBL = 'font:10px ui-monospace,monospace;letter-spacing:.08em;fill:var(--muted)';
  const VAL = 'font:600 17px ui-monospace,monospace;';
  const SM = 'font:11px ui-monospace,monospace;';

  const countIn = (str, L) => str.split('').filter(c => c === L).length;

  // run the real algorithm instrumented, one snapshot per step
  function buildStates(s, t) {
    const states = [];
    const letters = [...new Set((s + t).split(''))].sort();
    const counts = {};
    for (const L of letters) counts[L] = 0;
    const snap = (extra) => states.push(Object.assign(
      { s, t, letters, counts: Object.assign({}, counts) }, extra));

    if (s.length !== t.length) {
      snap({ phase: 'gate', done: true, result: false, line: 4,
        caption: 'size gate: s.size()=' + s.length + ' != t.size()=' + t.length + ', return false before touching the table' });
      return states;
    }
    snap({ phase: 'start', line: 5,
      caption: 'one table for both strings, all slots zero. s increments, t decrements' });
    for (let i = 0; i < s.length; ++i) {
      counts[s[i]] += 1;
      snap({ phase: 's', i, cur: s[i], line: 6,
        caption: "s[" + i + "]='" + s[i] + "': ++counts['" + s[i] + "' - 'a'], " + s[i] + ' rises to ' + counts[s[i]] });
    }
    snap({ phase: 'mid', line: 7,
      caption: 's consumed, the table holds the letter multiset of s. now t pays it back down' });
    for (let i = 0; i < t.length; ++i) {
      counts[t[i]] -= 1;
      snap({ phase: 't', i, cur: t[i], line: 7,
        caption: "t[" + i + "]='" + t[i] + "': --counts['" + t[i] + "' - 'a'], " + t[i] + ' falls to ' + counts[t[i]] });
    }
    const left = letters.filter(L => counts[L] !== 0);
    if (left.length === 0) {
      snap({ phase: 'end', done: true, result: true, line: 11,
        caption: 'scan the table: all slots zero, return true. a mismatch would leave a red leftover bar here' });
    } else {
      snap({ phase: 'end', done: true, result: false, line: 9,
        caption: 'scan the table: ' + left.map(L => L + '=' + counts[L]).join(', ') + ' left over, return false' });
    }
    return states;
  }

  function rowProgress(st) {
    if (st.phase === 's') return { sDone: st.i, sCur: st.i, tDone: 0, tCur: -1 };
    if (st.phase === 'mid') return { sDone: st.s.length, sCur: -1, tDone: 0, tCur: -1 };
    if (st.phase === 't') return { sDone: st.s.length, sCur: -1, tDone: st.i, tCur: st.i };
    if (st.phase === 'end') return { sDone: st.s.length, sCur: -1, tDone: st.t.length, tCur: -1 };
    return { sDone: 0, sCur: -1, tDone: 0, tCur: -1 };   // start, gate
  }

  function charRow(label, str, y, doneUpto, curIdx) {
    const kids = [svg('text', { x: 10, y, style: LBL }, label)];
    for (let k = 0; k < str.length; ++k) {
      const ink = k === curIdx ? 'var(--accent)' : k < doneUpto ? 'var(--muted)' : 'var(--ink)';
      const wt = k === curIdx ? '600 ' : '';
      kids.push(svg('text', { x: 34 + k * CH, y, style: 'font:' + wt + '17px ui-monospace,monospace;fill:' + ink }, str[k]));
    }
    return kids;
  }

  function colorFor(st, L, c) {
    if (st.phase === 'gate') return { bar: 'var(--muted)', op: 1, lbl: 'var(--muted)', letter: 'var(--muted)' };
    if (st.done) {
      if (c !== 0) return { bar: 'var(--bad)', op: 1, lbl: 'var(--bad)', letter: 'var(--bad)' };
      return { bar: 'var(--ok)', op: 1, lbl: 'var(--ok)', letter: 'var(--ok)' };
    }
    const cur = L === st.cur;
    if (c < 0) return { bar: 'var(--bad)', op: cur ? 1 : 0.6, lbl: cur ? 'var(--bad)' : 'var(--muted)', letter: cur ? 'var(--bad)' : 'var(--muted)' };
    return { bar: 'var(--accent)', op: cur ? 1 : 0.55, lbl: cur ? 'var(--accent)' : 'var(--muted)', letter: cur ? 'var(--accent)' : 'var(--muted)' };
  }

  // pure full repaint from one state
  function render(st) {
    const n = st.letters.length;
    // scale is derived from the input strings only, so it never jumps between states
    const peakUp = Math.max(1, ...st.letters.map(L => countIn(st.s, L)));
    const peakDown = Math.max(0, ...st.letters.map(L => countIn(st.t, L) - countIn(st.s, L)));
    const unit = Math.min(18, 56 / peakUp, peakDown > 0 ? 36 / peakDown : 18);
    const kids = [];

    const prog = rowProgress(st);
    kids.push(charRow('s', st.s, 18, prog.sDone, prog.sCur));
    kids.push(charRow('t', st.t, 40, prog.tDone, prog.tCur));

    const chartW = Math.max(1, n) * COL;
    kids.push(svg('line', { x1: 12, y1: BASE, x2: 12 + chartW, y2: BASE, style: 'stroke:var(--line);stroke-width:1' }));

    st.letters.forEach((L, idx) => {
      const c = st.counts[L];
      const cx = 12 + idx * COL + COL / 2;
      const col = colorFor(st, L, c);
      if (c !== 0) {
        const hgt = Math.abs(c) * unit;
        kids.push(svg('rect', {
          x: cx - BARW / 2, y: c > 0 ? BASE - hgt : BASE, width: BARW, height: hgt, rx: 3,
          style: 'fill:' + col.bar + ';fill-opacity:' + col.op
        }));
      }
      const vy = c > 0 ? BASE - c * unit - 6 : c < 0 ? BASE - c * unit + 13 : BASE - 6;
      kids.push(svg('text', { x: cx, y: vy, 'text-anchor': 'middle', style: SM + 'fill:' + col.lbl }, c));
      kids.push(svg('text', { x: cx, y: 172, 'text-anchor': 'middle', style: VAL + 'fill:' + col.letter }, L));
    });

    if (st.done) {
      kids.push(svg('text', {
        x: 12, y: 196,
        style: 'font:600 13px ui-monospace,monospace;fill:' + (st.result ? 'var(--ok)' : 'var(--bad)')
      }, 'return ' + st.result));
    }

    const W = Math.max(320, 34 + Math.max(st.s.length, st.t.length) * CH + 12, 12 + chartW + 12);
    return svg('svg', { viewBox: '0 0 ' + W + ' 206', style: 'width:100%;height:auto;display:block' }, kids);
  }

  const inS = h('input', { class: 'mini', type: 'text', value: 'anagram', 'aria-label': 'string s', style: 'width:96px' });
  const inT = h('input', { class: 'mini', type: 'text', value: 'nagaram', 'aria-label': 'string t', style: 'width:96px' });
  const clean = (v) => v.toLowerCase().replace(/[^a-z]/g, '').slice(0, 12);
  const apply = () => {
    const s = clean(inS.value), t = clean(inT.value);
    inS.value = s;
    inT.value = t;
    if (s || t) ctx.reset(buildStates(s, t));
  };
  [inS, inT].forEach(el => el.addEventListener('keydown', (e) => { if (e.key === 'Enter') apply(); }));
  const controls = h('div', { style: 'display:flex;gap:6px;align-items:center;flex-wrap:wrap' },
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 's'), inS,
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 't'), inT,
    h('button', { class: 'mini', type: 'button', onclick: apply }, 'run'),
    h('button', { class: 'mini', type: 'button', onclick: () => { inS.value = 'rat'; inT.value = 'car'; apply(); } }, 'rat vs car'),
    h('button', { class: 'mini', type: 'button', onclick: () => { inS.value = 'ab'; inT.value = 'a'; apply(); } }, 'ab vs a (gate)'));

  return { states: buildStates('anagram', 'nagaram'), render, controls };
});
