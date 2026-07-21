// counter | LC 2620 | Easy | https://leetcode.com/problems/counter/
// Approaches: 1) closure over a mutable counter, post-increment  <- primary  2) explicit offset
// JavaScript only on LeetCode. Constraints: -1000 <= n <= 1000, 0 <= calls.length <= 1000.
//
// The point is the closure. `n` is the outer function's parameter, so it lives in the returned
// function's lexical environment and survives after createCounter returns. Each call to
// createCounter builds a fresh environment, so two counters never share state. Hoisting the
// variable to module scope, or using `this`, breaks exactly that.
//
// `return n++` is post-increment: it yields the value before the bump, which is what makes the
// first call return n rather than n + 1. `return ++n` is off by one from the first call onward
// and both official examples catch it (10 vs 11, -2 vs -1).

// ===== Approach 1: closure over the parameter, post-increment. O(1) per call. PRIMARY.
/**
 * @param {number} n
 * @return {Function} counter
 */
var createCounter = function(n) {
    return function() {
        return n++;                          // yields n, then bumps it for next time
    };
};

// ===== Approach 2: keep the start value and count the calls separately. O(1) per call.
// Same closure, two bindings instead of one. Worth seeing because it makes the invariant explicit
// (the k-th call, zero indexed, returns start + k) and because it leaves the original n readable
// if the problem ever asked for a reset.
var createCounterOffset = function(n) {
    const start = n;
    let calls = 0;
    return function() {
        return start + calls++;
    };
};

if (require.main === module) {
    const assert = require('node:assert');

    for (const [tag, make] of [['closure', createCounter], ['offset', createCounterOffset]]) {
        {   // Example 1: n = 10, three calls.
            const counter = make(10);
            assert.deepStrictEqual([counter(), counter(), counter()], [10, 11, 12], `${tag} sample 1`);
        }

        {   // Example 2: n = -2, five calls. Negative start, crosses zero.
            const counter = make(-2);
            assert.deepStrictEqual([counter(), counter(), counter(), counter(), counter()],
                                   [-2, -1, 0, 1, 2], `${tag} sample 2`);
        }

        {   // Two counters from separate calls hold independent state. This is the whole problem:
            // a module-level `let count` passes both samples above and fails right here.
            const a = make(10);
            const b = make(10);
            assert.strictEqual(a(), 10, `${tag} a first`);
            assert.strictEqual(a(), 11, `${tag} a second`);
            assert.strictEqual(b(), 10, `${tag} b is untouched by a`);
            assert.strictEqual(a(), 12, `${tag} a resumes from its own state`);
            assert.strictEqual(b(), 11, `${tag} b resumes from its own state`);

            // A third counter with a different start must not disturb either.
            const c = make(-1000);
            assert.strictEqual(c(), -1000, `${tag} c first`);
            assert.strictEqual(a(), 13, `${tag} a still independent`);
            assert.strictEqual(b(), 12, `${tag} b still independent`);
        }

        {   // calls.length can be 0: creating a counter must not consume a value or throw.
            const counter = make(5);
            assert.strictEqual(typeof counter, 'function', `${tag} returns a function`);
            assert.strictEqual(counter(), 5, `${tag} first call after zero calls is still n`);
        }

        {   // Both ends of the stated n range, and the full 1000-call limit.
            for (const start of [-1000, 0, 1000]) {
                const counter = make(start);
                for (let k = 0; k < 1000; k++)
                    assert.strictEqual(counter(), start + k, `${tag} start ${start} call ${k}`);
            }
        }

        {   // The counter is a plain function value: detaching it from any receiver still works,
            // so an implementation leaning on `this` would fail here.
            const counter = make(3);
            const detached = make(3);
            const call = detached;
            assert.strictEqual(counter(), 3, `${tag} direct call`);
            assert.strictEqual(call(), 3, `${tag} detached call`);
            assert.strictEqual([counter].map((f) => f())[0], 4, `${tag} called through map`);
        }
    }

    console.log('counter: ok');
}
