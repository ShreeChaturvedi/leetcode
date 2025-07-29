'use strict';

// One-pass gap method on 1 -> 2 -> 3 -> 4 -> 5, remove n = 2 (node 4). A dummy roots the
// list so removing the head is no special case. lead scouts n+1 hops ahead, then lead and
// trail step in lockstep until lead falls off the end, leaving trail on the target's
// predecessor. The fixed gap, drawn as a brace, is the whole trick.
registerAnim('p22-gap', (ctx) => {
  const VALS = [1, 2, 3, 4, 5];
  const N = 2;                              // remove the 2nd node from the end (value 4)
  const NW = 54, NH = 40, NY = 64;
  const MID = NY + NH / 2;                  // link vertical center = 84
  const TOP = NY, BOT = NY + NH;            // box top 64, bottom 104
  const NULLSLOT = VALS.length + 1;         // slot 6 = null token
  const targetSlot = VALS.length - N + 1;   // node to remove -> slot 4
  const cx = (slot) => 74 + slot * 96;      // slot 0 dummy ... slot 6 null

  const VAL = 'font:600 17px ui-monospace,monospace;fill:var(--ink)';
  const LBL = 'font:10px ui-monospace,monospace';
  const PTR = 'font:700 11px ui-monospace,monospace';
  const NUL = 'font:italic 12px ui-monospace,monospace;fill:var(--muted)';
  const BRC = 'font:600 11px ui-monospace,monospace';

  const slotName = (sl) => sl === 0 ? 'dummy' : sl === NULLSLOT ? 'null' : 'node ' + VALS[sl - 1];

  // run the real algorithm, one snapshot per executed line
  function buildStates() {
    const st = [];
    let lead, trail, removed;
    const push = (o) => st.push(Object.assign({ lead, trail, removed }, o));

    push({ line: 4, phase: 'init',
      caption: 'dummy sits before the head, so removing the first node is the same as removing any other.' });
    lead = 0;
    push({ line: 5, phase: 'init',
      caption: 'lead starts at dummy. it will scout n+1 hops ahead to open the gap.' });
    trail = 0;
    push({ line: 6, phase: 'init',
      caption: 'trail also starts at dummy, one slot behind the real head.' });
    push({ line: 7, phase: 'foropen',
      caption: 'advance lead n+1 times. n is 2, so 3 hops. that one extra hop is what leaves trail on the predecessor.' });
    for (let i = 0; i <= N; i++) {
      lead = lead + 1;
      push({ line: 8, phase: 'open',
        caption: i < N ? 'hop ' + (i + 1) + ' of ' + (N + 1) + '. lead moves to ' + slotName(lead) + '.'
          : 'hop ' + (i + 1) + ' of ' + (N + 1) + '. gap is now n+1 = ' + (N + 1) + ' hops and it holds from here.' });
    }
    push({ line: 10, phase: 'wcheck',
      caption: 'lead is not null, so enter the walk. from here both pointers step together.' });
    while (lead !== NULLSLOT) {
      lead = lead + 1;
      push({ line: 11, phase: 'lead',
        caption: lead === NULLSLOT ? 'lead steps off the end onto null.'
          : 'lead steps to ' + slotName(lead) + '. for a beat the gap widens to n+2.' });
      trail = trail + 1;
      push({ line: 12, phase: 'trail',
        caption: lead === NULLSLOT
          ? 'trail lands on ' + slotName(trail) + ', exactly n+1 hops before null, the target\'s predecessor.'
          : 'trail catches up to ' + slotName(trail) + '. gap back to n+1.' });
    }
    push({ line: 10, phase: 'wexit',
      caption: 'lead is null, so the while condition fails and the loop stops.' });
    removed = targetSlot;
    push({ line: 14, phase: 'splice',
      caption: 'trail->next->next skips ' + slotName(targetSlot) + ', the 2nd from the end. it is unlinked.' });
    push({ line: 15, phase: 'return',
      caption: 'return dummy.next, node ' + VALS[0] + '. the list now reads 1 2 3 5.' });
    return st;
  }

  function render(s) {
    const W = 704, H = 190;
    const A = 'var(--accent)', OK = 'var(--ok)', WARN = 'var(--warn)', MUT = 'var(--muted)', LINE = 'var(--line)', BAD = 'var(--bad)';
    const kids = [];

    // legend
    const leg = [['lead', A], ['trail', OK], ['gap n+1', WARN]];
    let lx = 12;
    leg.forEach(([t, c]) => {
      kids.push(svg('line', { x1: lx, y1: 14, x2: lx + 16, y2: 14, style: 'stroke:' + c + ';stroke-width:2.5' }));
      kids.push(svg('text', { x: lx + 22, y: 18, style: LBL + ';fill:var(--muted)' }, t));
      lx += 96;
    });

    // present slots (0..len), target dropped after the splice
    const chain = [];
    for (let sl = 0; sl <= VALS.length; sl++) if (sl !== s.removed) chain.push(sl);

    // outgoing links between consecutive present slots, last -> null
    for (let k = 0; k < chain.length; k++) {
      const a = chain[k];
      const b = (k + 1 < chain.length) ? chain[k + 1] : NULLSLOT;
      const spliced = s.removed != null && a === s.removed - 1 && b === s.removed + 1;
      const headLink = s.phase === 'return' && a === 0 && b === 1;
      const hot = spliced || headLink;
      const col = hot ? A : MUT;
      const w = hot ? 2.6 : 1.4;
      const x1 = cx(a) + NW / 2, x2 = cx(b) - NW / 2;
      kids.push(svg('line', { x1, y1: MID, x2, y2: MID, style: 'stroke:' + col + ';stroke-width:' + w }));
      kids.push(svg('polygon', { points: x2 + ',' + MID + ' ' + (x2 - 7) + ',' + (MID - 4) + ' ' + (x2 - 7) + ',' + (MID + 4), style: 'fill:' + col }));
    }

    // dropped target node, drawn faded below its slot
    if (s.removed != null) {
      const dx = cx(s.removed), dy = MID + 44;
      kids.push(svg('rect', { x: dx - NW / 2, y: dy - NH / 2, width: NW, height: NH, rx: 7,
        style: 'fill:var(--panel);stroke:' + BAD + ';stroke-width:2;opacity:0.5' }));
      kids.push(svg('text', { x: dx, y: dy, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';opacity:0.5' }, VALS[s.removed - 1]));
      kids.push(svg('text', { x: dx, y: dy + NH / 2 + 12, 'text-anchor': 'middle', style: LBL + ';fill:' + BAD }, 'removed'));
    }

    // dummy + value boxes at the row
    for (let sl = 0; sl <= VALS.length; sl++) {
      if (sl === s.removed) continue;
      const x = cx(sl);
      const onLead = s.lead === sl, onTrail = s.trail === sl;
      const stroke = onLead ? A : onTrail ? OK : LINE;
      const sw = (onLead || onTrail) ? 2.4 : 1.2;
      kids.push(svg('rect', { x: x - NW / 2, y: NY, width: NW, height: NH, rx: 7,
        style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + sw }));
      if (sl === 0) {
        kids.push(svg('line', { x1: x - 9, y1: MID - 9, x2: x + 9, y2: MID + 9, style: 'stroke:' + LINE + ';stroke-width:1.4' }));
        kids.push(svg('text', { x, y: NY - 8, 'text-anchor': 'middle', style: LBL + ';fill:var(--muted)' }, 'dummy'));
      } else {
        kids.push(svg('text', { x, y: MID, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL }, VALS[sl - 1]));
      }
    }

    // null token, right of the list
    {
      const x = cx(NULLSLOT), onLead = s.lead === NULLSLOT;
      kids.push(svg('rect', { x: x - NW / 2, y: NY + 4, width: NW, height: NH - 8, rx: 6,
        style: 'fill:none;stroke:' + (onLead ? A : LINE) + ';stroke-width:' + (onLead ? 2 : 1) + ';stroke-dasharray:3 3' }));
      kids.push(svg('text', { x, y: MID, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: NUL }, 'null'));
    }

    // head label on the returned head
    if (s.phase === 'return') {
      kids.push(svg('text', { x: cx(1), y: NY - 8, 'text-anchor': 'middle', style: 'font:600 11px ui-monospace,monospace;fill:' + OK }, 'head'));
    }

    // lead pointer above (down arrow), hidden once we stop walking
    if (s.lead != null && s.phase !== 'splice' && s.phase !== 'return') {
      const x = cx(s.lead);
      kids.push(svg('text', { x, y: 34, 'text-anchor': 'middle', style: PTR + ';fill:' + A }, 'lead'));
      kids.push(svg('line', { x1: x, y1: 40, x2: x, y2: TOP - 4, style: 'stroke:' + A + ';stroke-width:1.5' }));
      kids.push(svg('polygon', { points: x + ',' + (TOP - 1) + ' ' + (x - 5) + ',' + (TOP - 9) + ' ' + (x + 5) + ',' + (TOP - 9), style: 'fill:' + A }));
    }

    // trail pointer below (up arrow)
    if (s.trail != null) {
      const x = cx(s.trail);
      const pred = s.phase === 'splice' || s.phase === 'return';
      kids.push(svg('polygon', { points: x + ',' + (BOT + 1) + ' ' + (x - 5) + ',' + (BOT + 9) + ' ' + (x + 5) + ',' + (BOT + 9), style: 'fill:' + OK }));
      kids.push(svg('line', { x1: x, y1: BOT + 9, x2: x, y2: BOT + 22, style: 'stroke:' + OK + ';stroke-width:1.5' }));
      kids.push(svg('text', { x, y: BOT + 34, 'text-anchor': 'middle', style: PTR + ';fill:' + OK }, pred ? 'trail = pred' : 'trail'));
    }

    // gap brace, from trail to lead, label carries the fixed n+1 distance
    const braceOn = ['open', 'wcheck', 'lead', 'trail'].includes(s.phase) && s.lead != null && s.trail != null && s.lead > s.trail;
    if (braceOn) {
      const x1 = cx(s.trail), x2 = cx(s.lead), y = BOT + 46, mid = (x1 + x2) / 2;
      const gap = s.lead - s.trail;
      const label = gap === N + 1 ? 'n+1 = ' + gap + ' hops' : gap + ' hops';
      kids.push(svg('line', { x1, y1: y, x2, y2: y, style: 'stroke:' + WARN + ';stroke-width:1.6' }));
      kids.push(svg('line', { x1, y1: y, x2: x1, y2: y - 6, style: 'stroke:' + WARN + ';stroke-width:1.6' }));
      kids.push(svg('line', { x1: x2, y1: y, x2, y2: y - 6, style: 'stroke:' + WARN + ';stroke-width:1.6' }));
      kids.push(svg('line', { x1: mid, y1: y, x2: mid, y2: y + 6, style: 'stroke:' + WARN + ';stroke-width:1.6' }));
      kids.push(svg('text', { x: mid, y: y + 20, 'text-anchor': 'middle', style: BRC + ';fill:' + WARN }, label));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
