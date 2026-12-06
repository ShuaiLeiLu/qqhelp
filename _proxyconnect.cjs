// ProxyCommand helper: tunnel stdin/stdout through HTTP CONNECT proxy 127.0.0.1:7890
const net = require('net');
const [proxyHost, proxyPort, host, port] = [process.argv[2], +process.argv[3], process.argv[4], process.argv[5]];
const s = net.connect(proxyPort, proxyHost, () => {
  s.write(`CONNECT ${host}:${port} HTTP/1.1\r\nHost: ${host}:${port}\r\n\r\n`);
});
let buf = Buffer.alloc(0), connected = false;
s.on('data', (d) => {
  buf = Buffer.concat([buf, d]);
  if (!connected) {
    const idx = buf.indexOf('\r\n\r\n');
    if (idx >= 0) {
      const head = buf.slice(0, idx).toString().split('\r\n')[0];
      if (!/ 2\d\d /.test(head)) { console.error('proxy: ' + head); process.exit(1); }
      connected = true;
      const rest = buf.slice(idx + 4);
      if (rest.length) process.stdout.write(rest);
      s.pipe(process.stdout);
      process.stdin.pipe(s);
    }
  }
});
s.on('error', (e) => { console.error('proxy err: ' + e.message); process.exit(1); });
s.on('close', () => process.exit(connected ? 0 : 1));