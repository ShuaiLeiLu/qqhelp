/**
 * 同步已取证的插件目录与原版 shark.json5。
 * 目录中的版块、接口证据及说明来自 REA 清单，插件默认值来自 .spz 解包清单。
 * 使用 --check 可检查目录是否需要重新同步。
 */
import { readFileSync, writeFileSync } from 'node:fs';
import JSON5 from 'json5';

const catalogPath = new URL('../src/shark/catalog.ts', import.meta.url);
const manifestRoot = new URL('../../../_shark/', import.meta.url);
const catalogSource = readFileSync(catalogPath, 'utf8');
const declaration = /^(export const SHARK_PLUGINS: SharkPlugin\[\] = )(\[[\s\S]*?^\]);/m;
const catalog = catalogSource.match(declaration);
if (!catalog) throw new Error('鲨鱼目录缺少 SHARK_PLUGINS 数据');

const plugins = JSON.parse(catalog[2]);
const manifestModule = 'manifest-defaults';
for (const plugin of plugins) {
  const manifestPath = new URL(encodeURIComponent(plugin.dir) + '/shark.json5', manifestRoot);
  const manifest = JSON5.parse(readFileSync(manifestPath, 'utf8'));
  const defaults = manifest['default-rule'] ?? {};
  if (typeof defaults !== 'object' || Array.isArray(defaults)) {
    throw new Error(`无效的 default-rule：${plugin.dir}`);
  }
  plugin.defaultRule = defaults;
  plugin.restart = manifest.restart ?? '';
  plugin.order = typeof manifest.order === 'number' ? manifest.order : null;
  plugin.modules = plugin.modules.filter(({ id }) => id !== manifestModule);

  const covered = new Set();
  for (const module of plugin.modules) {
    for (const feature of module.features) {
      for (const entry of feature.keys) {
        const key = entry.key.replace(/^shark\.rule\./, '');
        covered.add(key);
        if (Object.hasOwn(defaults, key)) entry.def = defaults[key];
      }
    }
  }
  const missing = Object.entries(defaults).filter(([key]) => !covered.has(key));
  if (missing.length) {
    plugin.modules.push({
      id: manifestModule,
      name: '清单默认配置',
      features: [{
        id: manifestModule,
        name: '清单中的其余配置项',
        desc: '原版清单定义的规则及默认值。',
        canonical: true,
        merged: [],
        keys: missing.map(([key, def]) => ({ key, def, desc: '' })),
      }],
    });
  }
}

const newline = catalog[2].includes('\r\n') ? '\r\n' : '\n';
const json = JSON.stringify(plugins, null, 2).replaceAll('\n', newline);
const updated = catalogSource.replace(declaration, (_, prefix) => prefix + json + ';');
if (updated !== catalogSource && process.argv.includes('--check')) {
  console.error('鲨鱼目录和原版清单不一致，请运行 node web/backend/scripts/gen-shark-catalog.mjs');
  process.exitCode = 1;
} else {
  if (updated !== catalogSource) writeFileSync(catalogPath, updated, 'utf8');
  console.log(`已核对 ${plugins.length} 份插件清单及目录默认值`);
}
