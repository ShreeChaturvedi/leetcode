// create-hello-world-function | LC 2667 | Easy | https://leetcode.com/problems/create-hello-world-function/
// JavaScript only: this is one of LeetCode's JS-track problems, there is no C++ editor for it.
// Approaches: 1) return a function that ignores its arguments and returns the literal  <- primary
//             2) the same thing via a closed-over constant, which is what the "closure" framing wants
// The point of the problem is that createHelloWorld is a function FACTORY: it returns a callable,
// not a string. The returned function must accept any arguments (0 to 10 per the constraints) and
// ignore all of them, so a rest parameter that is never read is the whole implementation.

/**
 * @return {Function}
 */
var createHelloWorld = function () {
    return function (...args) {
        return "Hello World";
    };
};

// ===== Approach 2: capture the value in the closure instead of inlining the literal.
// Identical behaviour, but it makes the captured-scope idea explicit: each call to the factory
// creates a fresh binding, and the returned function keeps that binding alive after the factory
// has returned.
var createHelloWorldClosure = function () {
    const greeting = "Hello World";
    return (...args) => greeting;
};

// ===== tests
const assert = require("assert");

for (const factory of [createHelloWorld, createHelloWorldClosure]) {
    const f = factory();
    assert.strictEqual(typeof f, "function");            // the factory returns a callable
    assert.strictEqual(f(), "Hello World");              // sample 1: no arguments
    assert.strictEqual(f({}, null, 42), "Hello World");  // sample 2: junk arguments
    assert.strictEqual(f(...Array(10).fill(0)), "Hello World");  // 10 args, the stated maximum
    assert.strictEqual(f(undefined), "Hello World");     // undefined is still an argument
    assert.strictEqual(f.call(null, 1, 2), "Hello World");  // `this` is irrelevant
    assert.strictEqual(f.apply({ a: 1 }, ["x"]), "Hello World");

    const g = factory();
    assert.notStrictEqual(f, g);                         // each call builds a new function object
    assert.strictEqual(g(), "Hello World");
    assert.strictEqual(f(), "Hello World");              // and the first one still works
}

console.log("create-hello-world-function: ok");

module.exports = createHelloWorld;
