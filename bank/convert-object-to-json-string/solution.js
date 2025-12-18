// convert-object-to-json-string | LC 2633 | Medium | https://leetcode.com/problems/convert-object-to-json-string/
// Approaches: 1) recursive dispatch on the value's type  <- primary
//             2) explicit stack, no recursion, for the maxNestingLevel <= 1000 case
// JavaScript only on LeetCode. Constraints: value is valid JSON, 1 <= JSON.stringify(object).length
// <= 1e5, maxNestingLevel <= 1000, all strings contain only alphanumeric characters.
//
// Three things decide whether this is right:
//   - Array.isArray comes BEFORE the typeof 'object' check. Arrays are objects, so testing typeof
//     first sends [1,2] down the object branch and produces {"0":1,"1":2}.
//   - null is typeof 'object' too, and it has no keys, so it must be handled before either.
//   - Key order is Object.keys() order, which is insertion order for string keys, so nothing gets
//     sorted. (Integer-like keys are ordered numerically by the engine; Object.keys reflects that
//     and so does this, since it just uses Object.keys.)
// Everything else (numbers, booleans) is String(value), and strings are the value wrapped in double
// quotes. The alphanumeric guarantee is what makes that last part safe: no escaping is needed.

// ===== Approach 1: recursion, one branch per JSON type. Time O(total output length),
// Space O(depth). PRIMARY.
/**
 * @param {null|boolean|number|string|Array|Object} object
 * @return {string}
 */
var jsonStringify = function (object) {
    if (object === null) return 'null';                       // before typeof: null is 'object'
    if (Array.isArray(object)) {                              // before typeof: arrays are 'object'
        return '[' + object.map(jsonStringify).join(',') + ']';
    }
    if (typeof object === 'object') {
        const parts = Object.keys(object).map(
            (key) => jsonStringify(key) + ':' + jsonStringify(object[key])
        );
        return '{' + parts.join(',') + '}';
    }
    if (typeof object === 'string') return '"' + object + '"';
    return String(object);                                    // number, boolean
};

// ===== Approach 2: iterative, explicit stack. Time O(total output length), Space O(depth).
// maxNestingLevel is 1000, which node handles recursively without trouble, so this is not required
// here. It is the answer to "what if the nesting were 1e5", and it is the pattern worth knowing:
// push a frame per container, re-visit it once per child, emit the closing bracket when its index
// runs past the end.
var jsonStringifyIterative = function (object) {
    const atom = (v) => {
        if (v === null) return 'null';
        if (typeof v === 'string') return '"' + v + '"';
        return String(v);
    };
    const isContainer = (v) => v !== null && typeof v === 'object';

    const out = [];
    // frame: { value, keys (null for arrays), i }
    const stack = [];
    const push = (v) => {
        if (!isContainer(v)) { out.push(atom(v)); return; }
        out.push(Array.isArray(v) ? '[' : '{');
        stack.push({ value: v, keys: Array.isArray(v) ? null : Object.keys(v), i: 0 });
    };

    push(object);
    while (stack.length) {
        const frame = stack[stack.length - 1];
        const isArr = frame.keys === null;
        const len = isArr ? frame.value.length : frame.keys.length;
        if (frame.i === len) {
            out.push(isArr ? ']' : '}');
            stack.pop();
            continue;
        }
        if (frame.i > 0) out.push(',');
        const idx = frame.i++;
        if (isArr) {
            push(frame.value[idx]);
        } else {
            const key = frame.keys[idx];
            out.push('"' + key + '":');
            push(frame.value[key]);
        }
    }
    return out.join('');
};

module.exports = { jsonStringify, jsonStringifyIterative };

if (require.main === module) {
    const assert = require('assert');

    for (const [name, fn] of [['recursive', jsonStringify], ['iterative', jsonStringifyIterative]]) {
        const eq = (input, want, why) => assert.strictEqual(fn(input), want, `${name}: ${why}`);

        // The four examples from the statement.
        eq({ y: 1, x: 2 }, '{"y":1,"x":2}', 'sample 1, insertion order not sorted order');
        eq({ a: 'str', b: -12, c: true, d: null },
            '{"a":"str","b":-12,"c":true,"d":null}', 'sample 2, all four primitives');
        eq({ key: { a: 1, b: [{}, null, 'Hello'] } },
            '{"key":{"a":1,"b":[{},null,"Hello"]}}', 'sample 3, nesting');
        eq(true, 'true', 'sample 4, a bare primitive');

        // Bare primitives.
        eq(null, 'null', 'null is not an object here');
        eq(false, 'false', 'false must not be confused with an empty value');
        eq(0, '0', 'zero is falsy but still emits 0');
        eq(-0, '0', 'String(-0) is "0", which matches JSON.stringify');
        eq('', '""', 'the empty string is a pair of quotes');
        eq('abc123', '"abc123"', 'alphanumeric string, no escaping needed');
        eq(1e21, '1e+21', 'String() and JSON.stringify agree on exponent form');
        eq(1.5, '1.5', 'fractional number');
        eq(-12, '-12', 'negative number');

        // Empty containers.
        eq([], '[]', 'empty array');
        eq({}, '{}', 'empty object');
        eq([[]], '[[]]', 'array holding an empty array');
        eq({ a: {} }, '{"a":{}}', 'object holding an empty object');

        // Arrays must not become objects: this is what an early typeof check breaks.
        eq([1, 2, 3], '[1,2,3]', 'flat array stays an array');
        eq([[1, 2], [3, [4, [5]]]], '[[1,2],[3,[4,[5]]]]', 'nested arrays');
        eq([null, true, 'x', 7], '[null,true,"x",7]', 'mixed primitives in an array');
        eq([{ a: [1, { b: 2 }] }], '[{"a":[1,{"b":2}]}]', 'arrays and objects alternating');

        // Nested objects.
        eq({ a: { b: { c: { d: 1 } } } }, '{"a":{"b":{"c":{"d":1}}}}', 'four levels of object');
        eq({ a: [], b: {}, c: null }, '{"a":[],"b":{},"c":null}', 'the three empty-ish values');

        // Key ordering: insertion order for string keys, numeric order for integer-like keys.
        const ordered = {};
        ordered.z = 1;
        ordered.a = 2;
        ordered.m = 3;
        eq(ordered, '{"z":1,"a":2,"m":3}', 'string keys keep insertion order');
        eq({ 2: 'b', 1: 'a', 10: 'c' }, '{"1":"a","2":"b","10":"c"}',
            'integer-like keys come out numerically, same as Object.keys');
        eq({ b: 1, 2: 2, a: 3, 1: 4 }, '{"1":4,"2":2,"b":1,"a":3}',
            'integer-like keys first, then string keys in insertion order');

        // Deep nesting: the stated maxNestingLevel is 1000.
        let deep = 0;
        let wantDeep = '0';
        for (let k = 0; k < 500; k++) {
            deep = [deep];
            wantDeep = '[' + wantDeep + ']';
        }
        eq(deep, wantDeep, '500 levels of nested arrays');

        let deepObj = 1;
        let wantObj = '1';
        for (let k = 0; k < 500; k++) {
            deepObj = { a: deepObj };
            wantObj = '{"a":' + wantObj + '}';
        }
        eq(deepObj, wantObj, '500 levels of nested objects');

        // Output near the 1e5 length limit.
        const big = { items: [] };
        for (let k = 0; k < 8000; k++) big.items.push({ id: k, ok: k % 2 === 0 });
        const bigOut = fn(big);
        assert.strictEqual(bigOut, JSON.stringify(big), `${name}: 8000-element payload`);
        assert.ok(bigOut.length > 100000 / 2, `${name}: payload is large`);

        // Randomized differential test against the built-in, which is the real specification.
        const randValue = (depth) => {
            const roll = Math.floor(Math.random() * (depth <= 0 ? 5 : 7));
            switch (roll) {
                case 0: return null;
                case 1: return Math.random() < 0.5;
                case 2: return Math.floor(Math.random() * 2000) - 1000;
                case 3: return Math.random() * 100 - 50;
                case 4: return Math.random().toString(36).slice(2, 8);   // alphanumeric
                case 5: {
                    const n = Math.floor(Math.random() * 4);
                    return Array.from({ length: n }, () => randValue(depth - 1));
                }
                default: {
                    const n = Math.floor(Math.random() * 4);
                    const o = {};
                    for (let k = 0; k < n; k++) {
                        o[Math.random().toString(36).slice(2, 7)] = randValue(depth - 1);
                    }
                    return o;
                }
            }
        };
        for (let t = 0; t < 2000; t++) {
            const v = randValue(4);
            assert.strictEqual(fn(v), JSON.stringify(v), `${name}: differential case ${t}`);
        }
    }

    console.log('convert-object-to-json-string: ok');
}
