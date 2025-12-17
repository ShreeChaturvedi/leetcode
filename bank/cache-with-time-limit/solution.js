// cache-with-time-limit | LC 2622 | Medium | https://leetcode.com/problems/cache-with-time-limit/
// Approaches: 1) Map + setTimeout eviction  <- primary  2) Map of expiry timestamps, lazy expiry
// JavaScript only on LeetCode. Constraints: 0 <= key, value <= 1e9, 0 <= duration <= 1000,
// 1 <= actions.length <= 100, 0 <= timeDelays[i] <= 1450.
//
// set returns whether an UNEXPIRED key was already there, and it overwrites both the value and
// the deadline. The bug everyone ships: overwriting without clearTimeout, so the first entry's
// timer fires later and deletes the refreshed key early.
//
// With eviction timers the map only ever holds live keys, so get is a plain lookup and count is
// map.size. That is the whole point of doing it with timers instead of timestamps.

// ===== Approach 1: Map + setTimeout. set/get/count all O(1). PRIMARY.
class TimeLimitedCache {
    constructor() {
        this.cache = new Map();                      // key -> { value, timer }
    }

    /**
     * @param {number} key
     * @param {number} value
     * @param {number} duration time until expiration in ms
     * @return {boolean} if un-expired key already existed
     */
    set(key, value, duration) {
        const existed = this.cache.has(key);
        if (existed) clearTimeout(this.cache.get(key).timer);   // cancel the OLD deadline
        const timer = setTimeout(() => this.cache.delete(key), duration);
        this.cache.set(key, { value, timer });
        return existed;
    }

    /**
     * @param {number} key
     * @return {number} value associated with key
     */
    get(key) {
        return this.cache.has(key) ? this.cache.get(key).value : -1;
    }

    /**
     * @return {number} count of non-expired keys
     */
    count() {
        return this.cache.size;
    }
}

// ===== Approach 2: store deadlines, expire lazily. set/get O(1), count O(n).
// No timers at all, so nothing keeps an event loop alive and nothing has to be cancelled. The
// cost is that dead entries linger until touched, so count() has to scan and purge.
// One real behavioural difference: with duration 0 the timer version still answers the value for
// the rest of the current tick (the timeout fires on the next macrotask), while this version
// treats the key as already dead. Everywhere else the two agree.
class TimeLimitedCacheLazy {
    constructor() {
        this.cache = new Map();                      // key -> { value, expiresAt }
    }

    set(key, value, duration) {
        const alive = this.isAlive(key);
        this.cache.set(key, { value, expiresAt: Date.now() + duration });
        return alive;
    }

    get(key) {
        return this.isAlive(key) ? this.cache.get(key).value : -1;
    }

    count() {
        let n = 0;
        for (const [key, entry] of this.cache) {
            if (entry.expiresAt > Date.now()) n++;
            else this.cache.delete(key);             // purge, safe to delete while iterating a Map
        }
        return n;
    }

    isAlive(key) {
        const entry = this.cache.get(key);
        if (entry === undefined) return false;
        if (entry.expiresAt > Date.now()) return true;
        this.cache.delete(key);
        return false;
    }
}

// ===== tests. Not part of the LeetCode submission.
// Timing is driven by awaited setTimeout, never a blocking wall-clock loop, and every test runs
// both implementations against the same schedule. Waits are absolute (t ms since the run started)
// so late timers do not compound into drift.
if (require.main === module) {
    const assert = require('node:assert');

    // A clock is relative to the moment it is created, so each block schedules from its own t=0.
    // Waiting on absolute times (rather than sleeping for deltas) keeps late timers from compounding.
    const clock = () => {
        const t0 = Date.now();
        return (t) => new Promise((r) => setTimeout(r, Math.max(0, t0 + t - Date.now())));
    };
    // Drop any timer the cache still holds so node's event loop drains and the process exits.
    const dispose = (c) => {
        if (c instanceof TimeLimitedCache) for (const e of c.cache.values()) clearTimeout(e.timer);
        c.cache.clear();
    };

    (async () => {
        for (const Cache of [TimeLimitedCache, TimeLimitedCacheLazy]) {
            const tag = Cache.name;

            {   // Statement example 1: set(1,42,100) at t=0, alive at t=50, gone at t=150.
                const c = new Cache();
                assert.strictEqual(c.set(1, 42, 100), false, `${tag} new key returns false`);
                await at(50);
                assert.strictEqual(c.get(1), 42, `${tag} live value at t=50`);
                assert.strictEqual(c.count(), 1, `${tag} count at t=50`);
                await at(150);
                assert.strictEqual(c.get(1), -1, `${tag} expired at t=150`);
                assert.strictEqual(c.count(), 0, `${tag} count after expiry`);
                dispose(c);
            }

            {   // Statement example 2: overwrite at t=40 extends the deadline to t=140 and reports true.
                const base = Date.now() - start;
                const rel = (t) => at(base + t);
                const c = new Cache();
                assert.strictEqual(c.set(1, 42, 50), false, `${tag} first set`);
                await rel(40);
                assert.strictEqual(c.set(1, 50, 100), true, `${tag} overwrite of a live key`);
                await rel(60);
                assert.strictEqual(c.get(1), 50, `${tag} new value before the old deadline`);
                await rel(120);
                // Past the ORIGINAL 50ms deadline. Fails if the first timer was never cancelled.
                assert.strictEqual(c.get(1), 50, `${tag} stale timer must not evict`);
                await rel(200);
                assert.strictEqual(c.get(1), -1, `${tag} expired at +200`);
                assert.strictEqual(c.count(), 0, `${tag} count 0 at +250`);
                dispose(c);
            }

            {   // Missing keys, several keys, and independent expiry.
                const base = Date.now() - start;
                const rel = (t) => at(base + t);
                const c = new Cache();
                assert.strictEqual(c.get(99), -1, `${tag} get on an empty cache`);
                assert.strictEqual(c.count(), 0, `${tag} count on an empty cache`);
                c.set(1, 10, 40);
                c.set(2, 20, 200);
                c.set(1000000000, 1000000000, 200);          // key and value at the stated bound
                assert.strictEqual(c.count(), 3, `${tag} three live keys`);
                await rel(90);
                assert.strictEqual(c.get(1), -1, `${tag} short key expired`);
                assert.strictEqual(c.get(2), 20, `${tag} long key alive`);
                assert.strictEqual(c.get(1000000000), 1000000000, `${tag} bound key alive`);
                assert.strictEqual(c.count(), 2, `${tag} count drops to 2`);
                // Re-setting an EXPIRED key reports false, not true.
                assert.strictEqual(c.set(1, 11, 200), false, `${tag} re-set after expiry`);
                assert.strictEqual(c.get(1), 11, `${tag} value after re-set`);
                dispose(c);
            }

            {   // Value 0 must not be confused with a miss, and -1 is a legal stored value only
                // in the sense that the caller cannot distinguish it; keys 0 and value 0 are real.
                const c = new Cache();
                c.set(0, 0, 200);
                assert.strictEqual(c.get(0), 0, `${tag} key 0 with value 0`);
                assert.strictEqual(c.count(), 1, `${tag} count with a zero key`);
                dispose(c);
            }
        }

        {   // duration 0, where the two implementations legitimately differ (see the header above).
            const c = new TimeLimitedCache();
            c.set(7, 7, 0);
            assert.strictEqual(c.get(7), 7, 'timer version: still live in the same tick');
            await new Promise((r) => setTimeout(r, 5));
            assert.strictEqual(c.get(7), -1, 'timer version: gone on the next tick');
            assert.strictEqual(c.count(), 0, 'timer version: count 0 after a 0ms duration');
            dispose(c);

            const l = new TimeLimitedCacheLazy();
            l.set(7, 7, 0);
            assert.strictEqual(l.get(7), -1, 'lazy version: dead immediately');
            dispose(l);
        }

        {   // 100 keys, the action limit, all set in one tick and all evicted together.
            const c = new TimeLimitedCache();
            for (let k = 0; k < 100; k++) assert.strictEqual(c.set(k, k * 2, 30), false);
            assert.strictEqual(c.count(), 100, '100 live keys');
            assert.strictEqual(c.get(42), 84, 'value of key 42');
            await new Promise((r) => setTimeout(r, 60));
            assert.strictEqual(c.count(), 0, 'all 100 evicted by their own timers');
            dispose(c);
        }

        console.log('cache-with-time-limit: ok');
    })();
}
