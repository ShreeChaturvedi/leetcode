// Pull the leetcode.com session cookies out of the already-running debug Chrome, so tools/lcget.py
// can read Premium problem statements instead of guessing them.
//
//   node tools/grab_cookies.js
//
// Attaches read-only over CDP (Storage.getCookies on the browser target). Does not open, navigate,
// or close anything. Writes scratch/leetcode_cookies.json, which is gitignored: it holds a live
// session token and must never be committed.
const fs = require('fs');
const path = require('path');

const OUT = path.join(__dirname, '..', 'scratch', 'leetcode_cookies.json');
const WANT = ['LEETCODE_SESSION', 'csrftoken'];

(async () => {
    const ver = await (await fetch('http://127.0.0.1:9222/json/version')).json();
    const ws = new WebSocket(ver.webSocketDebuggerUrl);
    const done = new Promise((resolve, reject) => {
        ws.onerror = reject;
        ws.onopen = () => ws.send(JSON.stringify({ id: 1, method: 'Storage.getCookies' }));
        ws.onmessage = (e) => {
            const msg = JSON.parse(e.data);
            if (msg.id !== 1) return;
            const jar = {};
            for (const c of msg.result.cookies || []) {
                if (c.domain.includes('leetcode.com') && WANT.includes(c.name)) jar[c.name] = c.value;
            }
            ws.close();
            resolve(jar);
        };
        setTimeout(() => reject(new Error('CDP timeout after 20s')), 20000);
    });

    const jar = await done;
    const missing = WANT.filter((k) => !jar[k]);
    if (missing.length) {
        console.error(`missing cookie(s): ${missing.join(', ')}. Is leetcode.com signed in?`);
        process.exit(1);
    }
    fs.mkdirSync(path.dirname(OUT), { recursive: true });
    fs.writeFileSync(OUT, JSON.stringify(jar), { mode: 0o600 });
    console.log(`wrote ${OUT} (${Object.keys(jar).join(', ')})`);
})().catch((e) => {
    console.error('grab_cookies failed:', e.message);
    process.exit(1);
});
