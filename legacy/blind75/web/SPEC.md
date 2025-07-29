# Fragment contract v2 (visual-first). Builder agents read this fully before writing anything.

The app is a drill console, not a document. The animation plus step-synced code is the hero of every problem. Prose is rationed: shapes first, words on demand (popovers, reveals, captions). The shell at `web/shell/shell.html` provides seg switching, tooltips, popover chips, syntax highlighting, the animation Stepper with code-line sync, quiz mode, theming. You produce two files in your assigned dir `web/fragments/NN-slug/`:

- `content.html` — one `<section class="problem">` fragment (no doctype, scripts, styles, or tables)
- `anim.js` — `registerAnim(...)` for every `data-anim` you reference

Plus `cpp/` with your compile-proof files. Touch nothing outside your fragment dir.

## content.html skeleton v2 (exact classes)

```html
<section class="problem" id="pNN" data-num="NN" data-diff="Easy|Medium|Hard">
  <header class="prob-head">
    <span class="pnum">NN</span>
    <h2>Problem Title</h2>
    <span class="badge d-e">Easy</span>            <!-- d-e / d-m / d-h -->
    <span class="badge cat">Linked list</span>
    <span class="chip" tabindex="0" data-pop="What to ask and say: clarifying question(s), then the complexity narration in one line each. Plain text.">interviewer</span>
    <span class="chip" tabindex="0" data-pop="Constraints, comma separated, plain text.">constraints</span>
  </header>

  <p class="brief">One or two short sentences of prompt. Hard cap 220 chars.</p>

  <div class="exs">
    <span class="ex"><code>[1,2,3,1]</code><i>=&gt;</i><code>true</code></span>
    <span class="ex"><code>[1,2,3,4]</code><i>=&gt;</i><code>false</code></span>
    <!-- 2-3 example chips max. No tables, no WHY column. Nuance goes in a .tip inside the brief. -->
  </div>

  <div class="approaches">
    <div class="segbar" role="tablist">
      <button class="seg is-active" role="tab">three pointers</button>
      <button class="seg" role="tab">recursive</button>
    </div>
    <div class="approach is-active">
      <p class="idea">One sentence: the idea. The animation captions carry the rest of the teaching.</p>
      <div class="board">
        <div class="anim" data-anim="pNN-name"></div>
        <pre class="code" data-sync><code>// HTML-escaped C++</code></pre>
      </div>
      <div class="cx"><span>Time <b>O(n)</b></span><span>Space <b>O(1)</b></span></div>
    </div>
    <!-- one .approach per .seg, same order. An approach without an animation drops the .board wrapper
         and uses a bare <pre class="code"><code> instead (no data-sync). -->
  </div>

  <div class="pitrow">
    <span class="pitlab">spot the bug</span>
    <details class="pit2"><summary>one-line hook naming what the snippet claims to do</summary>
      <pre class="code"><code>// short buggy snippet, HTML-escaped</code></pre>
      <details class="reveal"><summary>reveal</summary><p>The bug, one or two sentences.</p></details>
    </details>
    <!-- 1-3 pit2 blocks -->
  </div>
</section>
```

Rules the shell depends on:
- Seg buttons and .approach divs are matched BY INDEX. Same count, same order. Name segs by mechanism, lowercase.
- Everything inside `<pre class="code"><code>` is HTML-escaped (`&lt; &gt; &amp;`).
- No `<span class="tip">` inside code blocks. No tables anywhere. No `<script>`/`<style>`.
- Approach count: whatever is worth knowing, 1 is fine for a Hard with one real answer, max 3.

## Prose budget (hard, verifier-enforced)

- `.brief` max 220 chars. `.idea` exactly one sentence. `.ex` chips are code only.
- Interviewer material and constraints live ONLY in the header `.chip` popovers (data-pop, plain text, max ~240 chars each).
- No `<p>` outside `.brief`, `.idea`, and reveal bodies. If you feel a paragraph coming, turn it into animation captions, a tooltip, or cut it.
- Tooltips: `<span class="tip" tabindex="0" data-tip="1-2 plain-text sentences">term</span>` in brief/idea for jargon. Use them, they are the approved place for depth.

## Animations with code sync (the whole point of the app)

```js
registerAnim('pNN-name', (ctx) => {
  const states = [];
  // run the real algorithm instrumented. Every state:
  //   caption: REQUIRED, interviewer-style narration of this step
  //   line:    REQUIRED for new fragments, 1-based line number of the displayed code
  //            block in the same .board that this step is executing
  return {
    states,
    render(s, i) { /* PURE full repaint from s alone, return one Node */ },
    controls: optionalNode, // play-with-it widgets (input.mini / button.mini), call ctx.reset(newStates)
  };
});
```

- The shell highlights `line` in the adjacent `pre[data-sync]` and scrolls it into view as steps advance. Align your states to real lines of YOUR displayed snippet, count carefully, verify by hand.
- Because sync highlights whole lines, keep displayed snippets tight (under ~30 lines) and one statement per line.
- Use `//` comments only in synced snippets (per-line highlighting breaks `/* */`).
- Shell globals: `h(tag, attrs, ...kids)`, `svg(tag, attrs, ...kids)` (SVG namespace), `esc(str)`.
- SVG root: `viewBox` plus `style="width:100%;height:auto;display:block"`. Make it BIG and legible: node/cell text 16px+, this is the main visual. 12-24 states.
- Colors only via style attributes with CSS vars (`style="fill:var(--accent)"`), never presentation attributes. Available: `--ink --muted --line --panel --bg --accent --ok --warn --bad`. accent = current focus, ok = matched/done, bad = conflict, muted/line = inactive.
- Pointer-style problems (linked lists, two pointers, windows): draw labeled pointer arrows (prev/cur/next, lo/mid/hi, l/r) that move between states. That movement IS the lesson.
- `controls` encouraged where playing helps (edit target/input, randomize).

## C++ style (his voice: see web/fragments/18-* once built, plus solutions/13 and 14)

- NO fixed-width integer types anywhere, prose included. `int` for values, `std::size_t` for indices/sizes/counts (encouraged), `long long` only if overflow demands it.
- No magic constants. Hash mixing is `h = h * 31 + x`.
- `std::` explicit always. snake_case functions, `const` refs for read-only params, `++i`, structured bindings, range-for, `.contains()`, `insert().second`, early returns. Short invariant comment above the function, one line.
- Linked-list problems: displayed snippet may assume `struct ListNode { int val; ListNode* next; };` exists (say so in a code comment). Your cpp/ proof defines it and builds/frees real lists in the asserts.
- MANDATORY before returning: every C++ block extracted to `cpp/`, compiled `g++ -std=c++20 -Wall -Wextra -Werror`, run with asserts covering the examples plus one edge case. Pitfall snippets exempt from compiling clean but must contain only the intended bug.

## Prose rules (hard)

Terse, sentence case everywhere. No em dashes (commas or periods). No semicolons in prose. ASCII apostrophes. No "not X but Y", no "note that", no filler, no self-description.

## Pitfall material (his real slip classes, pick what fits)

Near-twin variable typos (`nums`/`num`, `counts`/`count`), inverted boolean returns (`insert().second`), `size_t` reverse-loop underflow, `std::max` mixed-type failure, losing `next` before rewiring a list, returning the wrong node (`head` vs `prev`, `dummy` vs `dummy.next`), off-by-one bucket sizing, `std::greater` making a min-heap, `<=` vs `<` on binary search boundaries, `hi = mid` vs `mid - 1` skipping the answer.

## Definition of done (verifier rechecks independently)

1. Skeleton v2 exact: one section, id `pNN`, seg count == approach count, brief + exs + chips present, pitrow with reveals, no tables, no p outside brief/idea/reveals.
2. Every C++ block compiles clean and asserts pass. 3. `node --check anim.js` passes, every data-anim registered, every state has caption, new fragments have `line` on every state and the numbers match the displayed snippet. 4. Zero fixed-width integer types. 5. Prose budgets and rules held.
