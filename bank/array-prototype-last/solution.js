// array-prototype-last | LC 2619 | Easy | https://leetcode.com/problems/array-prototype-last/
// JavaScript-only problem: the answer is a mutation of Array.prototype, not a function LeetCode calls.
// Approaches: 1) plain prototype assignment, length check  <- primary (what LeetCode wants)
//             2) Object.defineProperty, non-enumerable (what you would actually ship)
'use strict';
const assert = require('assert');

// ===== Approach 1: assign onto Array.prototype and branch on length. PRIMARY.
// This is the exact block that pastes into LeetCode.
//
// Two things decide this problem:
//   - `this` inside the method is the array itself, so `this.length` and `this[i]` are the whole API.
//   - The empty case must be detected by LENGTH, not by the value. The array is JSON.parse output, so
//     it can legitimately contain null (and a sparse/absent slot reads as undefined). Writing
//     `return this[this.length - 1] ?? -1` or `|| -1` passes the samples and then returns -1 for
//     [1, 2, null], whose real answer is null. `this[-1]` on an empty array is undefined, so
//     `this.at(-1) ?? -1` has the same bug.
/**
 * @return {null|boolean|number|string|Array|Object}
 */
Array.prototype.last = function () {
    return this.length === 0 ? -1 : this[this.length - 1];
};

// ===== Approach 2: same logic, defined non-enumerable.
// Kept because it is the one real lesson hiding in an easy problem: a bare `Array.prototype.last = ...`
// creates an ENUMERABLE property, so from that moment every `for (const k in someArray)` in the program
// also yields "last". Object.defineProperty defaults enumerable to false and avoids that. Installed
// here under a different name so the primary above stays the thing under test.
Object.defineProperty(Array.prototype, 'lastDefineProperty', {
    value: function () {
        return this.length === 0 ? -1 : this[this.length - 1];
    },
    writable: true,
    configurable: true,
    enumerable: false,
});

// ===== tests
{
    // Samples from the statement.
    assert.strictEqual([null, {}, 3].last(), 3);
    assert.strictEqual([].last(), -1);

    // Empty array, the only case that returns -1.
    assert.strictEqual(JSON.parse('[]').last(), -1);

    // Single element.
    assert.strictEqual([7].last(), 7);

    // Falsy and null-ish last elements must come back as themselves, not as -1. This is what
    // `?? -1` / `|| -1` breaks.
    assert.strictEqual([1, 2, null].last(), null);
    assert.strictEqual([1, 2, 0].last(), 0);
    assert.strictEqual([1, 2, false].last(), false);
    assert.strictEqual([1, 2, ''].last(), '');

    // A real -1 element is indistinguishable from the empty answer, and that is fine: both are -1.
    assert.strictEqual([-1].last(), -1);

    // Nested values survive by reference, not by copy.
    {
        const obj = { a: 1 };
        const arr = [1, [2, 3], obj];
        assert.strictEqual(arr.last(), obj);
        assert.deepStrictEqual([1, [2, 3]].last(), [2, 3]);
    }

    // Works on any array, including one built by JSON.parse as the statement promises, and at the
    // stated maximum length of 1000.
    {
        const parsed = JSON.parse('[null, {"a": 1}, "s", true, 3]');
        assert.strictEqual(parsed.last(), 3);
        const big = Array.from({ length: 1000 }, (_, i) => i);
        assert.strictEqual(big.last(), 999);
        assert.strictEqual(big.length, 1000);   // last() must not mutate the array
    }

    // The method is inherited, not an own property of any array.
    assert.strictEqual(Object.prototype.hasOwnProperty.call([1, 2], 'last'), false);
    assert.strictEqual(typeof [].last, 'function');

    // Approach 2 agrees, and is invisible to for-in where the plain assignment is not.
    assert.strictEqual([1, 2, 3].lastDefineProperty(), 3);
    assert.strictEqual([].lastDefineProperty(), -1);
    assert.strictEqual([1, 2, null].lastDefineProperty(), null);
    {
        const keys = [];
        for (const k in [10, 20]) keys.push(k);
        assert.ok(keys.includes('last'), 'plain assignment is enumerable, so for-in sees it');
        assert.ok(!keys.includes('lastDefineProperty'), 'defineProperty default is non-enumerable');
    }
}

console.log('array-prototype-last: ok');
