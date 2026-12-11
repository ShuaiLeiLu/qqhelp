import { createHash } from 'node:crypto';
import { readFileSync, writeFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';

const readWorkspaceFile = (name) => readFileSync(new URL(`../${name}`, import.meta.url));
const sha256 = (data) => createHash('sha256').update(data).digest('hex');
const hex = (number) => `0x${number.toString(16).toUpperCase()}`;
const original = readWorkspaceFile('QQHelper_1547.exe');
const unpacked = readWorkspaceFile('QQHelper_unpacked.exe');
const resourceDump = readWorkspaceFile('_unpacked2/rsrc.bin');

function peResources(binary) {
  const pe = binary.readUInt32LE(0x3c);
  if (binary.toString('binary', pe, pe + 4) !== 'PE\0\0') throw new Error('Expected a PE file');
  const optional = pe + 24;
  if (binary.readUInt16LE(optional) !== 0x10b) throw new Error('Expected a PE32 image');
  const imageBase = binary.readUInt32LE(optional + 28);
  const sectionTable = optional + binary.readUInt16LE(pe + 20);
  const sections = Array.from({ length: binary.readUInt16LE(pe + 6) }, (_, index) => {
    const offset = sectionTable + index * 40;
    return {
      rva: binary.readUInt32LE(offset + 12),
      size: binary.readUInt32LE(offset + 16),
      fileOffset: binary.readUInt32LE(offset + 20),
    };
  });
  function fileOffset(rva, size) {
    const section = sections.find((entry) => rva >= entry.rva && rva + size <= entry.rva + entry.size);
    return section ? section.fileOffset + rva - section.rva : null;
  }

  const resourceRva = binary.readUInt32LE(optional + 112);
  const resourceStart = fileOffset(resourceRva, 16);
  if (resourceStart === null) throw new Error('Resource directory has no file backing');
  const resourceSection = sections.find((section) => section.rva === resourceRva);
  function directoryName(raw) {
    if ((raw >>> 31) === 0) return raw;
    const offset = resourceStart + (raw & 0x7fffffff);
    return binary.toString('utf16le', offset + 2, offset + 2 + 2 * binary.readUInt16LE(offset));
  }
  function leavesAt(relativeOffset, path = []) {
    const start = resourceStart + relativeOffset;
    const count = binary.readUInt16LE(start + 12) + binary.readUInt16LE(start + 14);
    return Array.from({ length: count }, (_, index) => {
      const entry = start + 16 + index * 8;
      const nextPath = [...path, directoryName(binary.readUInt32LE(entry))];
      const child = binary.readUInt32LE(entry + 4);
      if ((child >>> 31) === 1) {
        if (nextPath.length > 3) throw new Error(`Unexpected resource path ${nextPath.join('/')}`);
        return leavesAt(child & 0x7fffffff, nextPath);
      }
      const dataEntry = resourceStart + child;
      const rva = binary.readUInt32LE(dataEntry);
      const size = binary.readUInt32LE(dataEntry + 4);
      return [{ path: nextPath, rva, size, fileOffset: fileOffset(rva, size) }];
    }).flat();
  }

  return { imageBase, leaves: leavesAt(0), resourceSection };
}

const ansi = new TextDecoder('gb18030', { fatal: true });
const utf8 = new TextDecoder('utf-8', { fatal: true });

class DfmReader {
  constructor(bytes, fileOffset) {
    this.bytes = bytes;
    this.fileOffset = fileOffset;
    this.offset = 4;
  }

  take(size) {
    if (size < 1 || this.offset + size > this.bytes.length) {
      throw new Error(`Invalid ${size}-byte read at ${hex(this.fileOffset + this.offset)}`);
    }
    const part = this.bytes.subarray(this.offset, this.offset + size);
    this.offset += size;
    return part;
  }

  byte() {
    return this.take(1)[0];
  }

  length() {
    return this.take(4).readUInt32LE();
  }

  str(size = this.byte(), decoder = ansi) {
    return size === 0 ? '' : decoder.decode(this.take(size));
  }

  untilEnd(readItem) {
    const items = [];
    while (this.bytes[this.offset] !== 0) items.push(readItem());
    this.byte();
    return items;
  }

  properties() {
    return this.untilEnd(() => {
      const offset = this.fileOffset + this.offset;
      return { offset, name: this.str(), ...this.value() };
    });
  }

  value() {
    const tag = this.byte();
    switch (tag) {
      case 0: return { tag, value: null };
      case 1: return { tag, value: this.untilEnd(() => this.value().value) };
      case 2: return { tag, value: this.take(1).readInt8() };
      case 3: return { tag, value: this.take(2).readInt16LE() };
      case 4: return { tag, value: this.take(4).readInt32LE() };
      case 5: return { tag, value: { extended80: this.take(10).toString('hex') } };
      case 6:
      case 7: return { tag, value: this.str() };
      case 8: return { tag, value: false };
      case 9: return { tag, value: true };
      case 10: {
        const size = this.length();
        const offset = this.fileOffset + this.offset;
        if (size) this.take(size);
        return { tag, value: { binary: { offset, size } } };
      }
      case 11: return { tag, value: this.untilEnd(() => this.str()) };
      case 12: return { tag, value: this.str(this.length()) };
      case 13: return { tag, value: null };
      case 14: return { tag, value: this.untilEnd(() => this.collectionItem()) };
      case 15: return { tag, value: this.take(4).readFloatLE() };
      case 16: return { tag, value: { currencyUnits: this.take(8).readBigInt64LE().toString() } };
      case 17:
      case 21: return { tag, value: this.take(8).readDoubleLE() };
      case 18: {
        const count = this.length();
        return { tag, value: count ? this.take(count * 2).toString('utf16le') : '' };
      }
      case 19: return { tag, value: { int64: this.take(8).readBigInt64LE().toString() } };
      case 20: return { tag, value: this.str(this.length(), utf8) };
      default: throw new Error(`Unknown value type ${hex(tag)} at ${hex(this.fileOffset + this.offset - 1)}`);
    }
  }

  collectionItem() {
    const itemTag = this.bytes[this.offset];
    const index = [2, 3, 4].includes(itemTag) ? this.value().value : undefined;
    if (this.byte() !== 1) throw new Error(`Invalid collection item at ${hex(this.fileOffset + this.offset - 1)}`);
    return { index, properties: this.properties() };
  }

  object() {
    const offset = this.fileOffset + this.offset;
    const marker = this.bytes[this.offset];
    const flags = marker >= 0xf0 ? this.byte() & 0x0f : 0;
    const childPosition = (flags & 2) !== 0 ? this.value().value : undefined;
    const className = this.str();
    const name = this.str();
    if (!/^[A-Za-z_][0-9A-Za-z_]*$/.test(className) || !/^[0-9A-Za-z_]*$/.test(name)) {
      throw new Error(`Unexpected component name at ${hex(offset)} (${className}, ${name})`);
    }
    const properties = this.properties();
    const children = this.untilEnd(() => this.object());
    return { offset, className, name, flags, childPosition, properties, children };
  }
}

const packedPe = peResources(original);
const unpackedPe = peResources(unpacked);
const section = unpackedPe.resourceSection;
if (!section || !unpacked.subarray(section.fileOffset, section.fileOffset + section.size).equals(resourceDump)) {
  throw new Error('The reconstructed PE .rsrc section and the checked-in resource dump differ');
}

const originalLeaves = new Map(packedPe.leaves.map((leaf) => [JSON.stringify(leaf.path), leaf]));
const forms = unpackedPe.leaves.flatMap((leaf) => {
  if (leaf.path[0] !== 10 || leaf.fileOffset === null) return [];
  const bytes = unpacked.subarray(leaf.fileOffset, leaf.fileOffset + leaf.size);
  if (bytes.toString('ascii', 0, 4) !== 'TPF0') return [];
  const packedLeaf = originalLeaves.get(JSON.stringify(leaf.path));
  if (packedLeaf?.rva !== leaf.rva || packedLeaf?.size !== leaf.size) {
    throw new Error(`Original PE resource metadata changed for ${leaf.path.join('/')}`);
  }
  const reader = new DfmReader(bytes, leaf.fileOffset);
  const root = reader.object();
  if (reader.offset !== leaf.size || leaf.path[1] !== root.className.toUpperCase()) {
    throw new Error(`${root.className} does not match resource ${leaf.path.join('/')} or ends at ${reader.offset}/${leaf.size}`);
  }
  const va = leaf.rva + unpackedPe.imageBase;
  const sha = sha256(bytes);
  return [{ ...leaf, va, sha, root }];
}).sort((a, b) => a.va - b.va);

const magicOffsets = [];
for (let offset = resourceDump.indexOf('TPF0'); offset >= 0; offset = resourceDump.indexOf('TPF0', offset + 4)) {
  magicOffsets.push(section.fileOffset + offset);
}
if (forms.length !== magicOffsets.length || forms.some((form, index) => form.fileOffset !== magicOffsets[index])) {
  throw new Error('The decoded resource leaves do not account for all .rsrc TPF0 signatures');
}

function flatten(root, parentPath = '') {
  const path = [parentPath, root.name || hex(root.offset)].filter(Boolean).join('/');
  return [{ path, ...root }, ...root.children.flatMap((child) => flatten(child, path))];
}

const named = (record, name) => record.properties.find((property) => property.name === name)?.value;
const fieldPattern = /^(?:On[A-Z]\w*|Text|EditText|ItemIndex|Items(?:\.Strings)?|Lines(?:\.Strings)?|Strings|Values|Buttons|Panels|Columns|Nodes|TabIndex|ActivePage|RestoreOn|PopupMenu|DropDownMenu|Menu|Action|ShortCut|Default|Cancel|Enabled|Visible|TabVisible|ReadOnly|Checked|State|AllowGrayed|Value|Min|Max|Minimum|Maximum|MinValue|MaxValue|Increment|MaxLength|MinLength|Mask|EditMask|SelStart|SelLength|Position|Kind|ModalResult|Interval|CheckStyle|ButtonStyle|ButtonKind|DropDownCount|AutoCheck|RadioItem|GroupIndex|PasswordChar|Dialog|HotKey|KeyPreview|SelCount|MultiSelect|Tag)$/;
const isTab = (node) => /TabSheet$/i.test(node.className);
const isMenu = (node) => /(?:PopupMenu|MainMenu)$/i.test(node.className);
const isItem = (node) => /MenuItem$/i.test(node.className);
const isTimer = (node) => /Timer$/i.test(node.className);
const isList = (node) => /ListView$/i.test(node.className);
const isButton = (node) => /^T(?:s|Rz)?(?:BitBtn|Button|SpeedButton|ToolButton|MenuButton)$/i.test(node.className);
const isInput = (node) => /(?:CheckBox|CheckListBox|RadioButton|RadioGroup|ComboBox|Edit|Memo|TrackBar|UpDown|DateTimePicker|ColorBox|ListBox|HotKey|MaskEdit|SpinEdit)$/i.test(node.className);
const isSetting = (node) => isInput(node) && !/(?:RichEdit|StaticText)$/i.test(node.className);
const asMarkdownText = (text) => String(text).replaceAll('&', '&amp;').replaceAll('<', '&lt;').replaceAll('>', '&gt;').replaceAll('|', '&#124;').replaceAll('`', '&#96;').replaceAll(/\r?\n/g, '<br>').replaceAll(/[\x00-\x08\x0B-\x1F]/g, (character) => `\\u${character.charCodeAt(0).toString(16).padStart(4, '0')}`);
const code = (value) => {
  const display = String(value).replaceAll('|', '\\|');
  const longestBacktickRun = Math.max(0, ...[...display.matchAll(/`+/g)].map((match) => match[0].length));
  return longestBacktickRun === 0 ? `\`${display}\`` : `${'`'.repeat(longestBacktickRun + 1)} ${display} ${'`'.repeat(longestBacktickRun + 1)}`;
};
const cell = (value) => value === undefined || value === '' ? '—' : asMarkdownText(value);

function printProperty(property) {
  if (property.tag === 14) {
    return property.value.map((item) => {
      const properties = Object.fromEntries(item.properties.map(({ name, value }) => [name, value]));
      return item.index === undefined ? properties : { index: item.index, ...properties };
    });
  }
  return property.value;
}

const summarizedForms = forms.map((form) => {
  const nodes = flatten(form.root);
  return {
    ...form,
    nodes,
    counts: {
      tabs: nodes.filter(isTab).length,
      input: nodes.filter(isSetting).length,
      lists: nodes.filter(isList).length,
      buttons: nodes.filter(isButton).length,
      menus: nodes.filter(isMenu).length,
      items: nodes.filter(isItem).length,
      timers: nodes.filter(isTimer).length,
    },
  };
});

const formByName = (name) => summarizedForms.find((form) => form.root.name === name);
const main = formByName('Main');
const nc = formByName('NCOptionForm');
const mc = formByName('MCOptionForm');
const controls = summarizedForms.reduce((total, form) => total + form.nodes.length - 1, 0);

const lines = [
  '# QQHelper 1547 原版窗体、操作入口与设置清单',
  '',
  `本清单记录 QQHelper 1547 的 ${forms.length} 个 Delphi DFM 窗体和 ${controls} 个子组件。按窗体、组件路径、原版资源地址或事件名搜索，可以定位操作入口和选项。`,
  '',
  '## 证据与取值',
  '',
  `- 发行文件 [QQHelper_1547.exe](../QQHelper_1547.exe) 的 SHA-256 为 \`${sha256(original)}\`。部分资源 RVA 位于原始文件的打包区，对应展开长度超出 PE 文件后备范围。`,
  `- 重建分析文件 [QQHelper_unpacked.exe](../QQHelper_unpacked.exe) 的 SHA-256 为 \`${sha256(unpacked)}\`。REA 的 PE 资源证据为 \`ev_878c078018576e75d58e94ab106479737ab67121cfbc4d40aaa0805d8f675e31\`，包含 ${unpackedPe.leaves.length} 个资源数据叶。`,
  `- 重建文件的 \`.rsrc\` 与 [资源段转储](../_unpacked2/rsrc.bin) 字节一致，段 SHA-256 为 \`${sha256(resourceDump)}\`。${forms.length} 个 \`RT_RCDATA\` 数据项的资源名、语言、RVA 与声明长度均与发行文件的目录项一致，每个解码都读到其声明边界，并覆盖资源段内全部 \`TPF0\` 起点。`,
  '- 表内的 VA 以映像基址 `0x400000` 相加得出，组件偏移相对重建 PE 文件。窗体表中的 SHA-256 校验各自整段 DFM。',
  '- 属性按窗体内序列化值读取。布尔码 `0x08` 为 `false`，`0x09` 为 `true`。`—` 表示本列无序列化值。类默认值、启动加载的用户配置与事件计算值需要代码或受控运行证据。[Delphi TValueType](https://docwiki.embarcadero.com/Libraries/Athens/en/System.Classes.TValueType)',
  '- 组件清单展示交互相关属性和事件绑定。菜单项可能引用公共事件，页签可由程序切换可见性，定时器间隔也可由选项覆盖。当前取值均来自资源。',
  '',
  '可在仓库根目录重新生成或核对。',
  '',
  '```powershell',
  'node tools/qqhelper-dfm-inventory.mjs',
  'node tools/qqhelper-dfm-inventory.mjs --check',
  'node tools/qqhelper-dfm-inventory.mjs --json',
  '```',
  '',
  '`--json` 向标准输出写出可查询的完整窗体树节点，其中保留属性标签、解码值和文件偏移。二进制块仅记录字节数及偏移。',
  '',
  '## 窗体索引',
  '',
  '| 窗体类 | 标题 | VA | 重建 PE 偏移 | 字节数 | 子组件 | DFM SHA-256 |',
  '|---|---|---:|---:|---:|---:|---|',
  ...summarizedForms.map((form) => `| [${form.root.className}](#${form.root.className.toLowerCase()}) | ${cell(named(form.root, 'Caption'))} | ${code(hex(form.va))} | ${code(hex(form.fileOffset))} | ${form.size} | ${form.nodes.length - 1} | ${code(form.sha)} |`),
  '',
  '## 主窗体与设置统计',
  '',
  '| 窗体 | 页签 | 子组件 | 输入与选择类控件 | 列表视图 | 按钮类 | 菜单容器 | 菜单项（含分隔） | 定时器 |',
  '|---|---:|---:|---:|---:|---:|---:|---:|---:|',
  ...[main, nc, mc].map((form) => {
    const c = form.counts;
    return `| ${code(form.root.className)} | ${c.tabs} | ${form.nodes.length - 1} | ${c.input} | ${c.lists} | ${c.buttons} | ${c.menus} | ${c.items} | ${c.timers} |`;
  }),
  '',
  `计数按 DFM 组件类统计。输入与选择类含编辑框、组合框、列表框、复选框和单选控件等。农场的 ${nc.counts.input + nc.counts.lists} 项和牧场的 ${mc.counts.input + mc.counts.lists} 项设置控件分别计入各自的列表视图。主窗体的 ${main.counts.menus} 个菜单容器和 ${main.counts.items} 个菜单项合计为 ${main.counts.menus + main.counts.items} 个菜单相关组件。`,
  '',
  '## 主窗体页签',
  '',
  '| 路径 | 标题 | 序列化可见性 |',
  '|---|---|---|',
  ...main.nodes.filter(isTab).map((node) => `| ${code(node.path)} | ${cell(named(node, 'Caption'))} | ${cell(named(node, 'TabVisible'))} |`),
  '',
  '## 主窗体弹出菜单',
  '',
  '| 菜单 | 组件与绑定属性 | 条目（含分隔） | 分隔线 |',
  '|---|---|---:|---:|',
  ...main.nodes.filter(isMenu).map((node) => {
    const owners = main.nodes.flatMap((owner) => owner.properties
      .filter((property) => property.tag === 7 && property.value === node.name)
      .map((property) => code(`${owner.name}.${property.name}`)));
    const items = main.nodes.filter((item) => isItem(item) && item.path.startsWith(`${node.path}/`));
    const separators = items.filter((item) => named(item, 'Caption') === '-').length;
    return `| ${code(node.name)} | ${owners.join('、') || '—'} | ${items.length} | ${separators} |`;
  }),
  '',
  '## 主窗体定时器',
  '',
  '| 定时器 | 间隔（毫秒） | 启用 | 事件 |',
  '|---|---:|---|---|',
  ...main.nodes.filter(isTimer).map((node) => `| ${code(node.name)} | ${cell(named(node, 'Interval'))} | ${cell(named(node, 'Enabled'))} | ${cell(named(node, 'OnTimer'))} |`),
  '',
  '## 农牧设置页签',
  '',
  '| 页签路径 | 标题 | 输入与选择类控件 |',
  '|---|---|---:|',
  ...[nc, mc].flatMap((form) => form.nodes.filter(isTab).map((node) => {
    const count = form.nodes.filter((candidate) => candidate.path.startsWith(`${node.path}/`) && isSetting(candidate)).length;
    return `| ${code(node.path)} | ${cell(named(node, 'Caption'))} | ${count} |`;
  })),
  '',
  '## 逐窗体组件清单',
  '',
];

for (const form of summarizedForms) {
  lines.push(
    `### ${form.root.className}`,
    '',
    `资源 ${code(form.path.join('/'))}，VA ${code(hex(form.va))}。`,
    '',
    '| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |',
    '|---|---|---|---|---:|',
  );
  for (const node of form.nodes) {
    const titles = [named(node, 'Caption'), named(node, 'Hint'), named(node, 'TextHint')].filter((value) => value !== undefined && value !== '');
    const fields = node.properties.filter((property) => fieldPattern.test(property.name));
    const details = fields.map((property) => code(`${property.name}=${JSON.stringify(printProperty(property))}`));
    lines.push(`| ${code(node.path)} | ${code(node.className)} | ${titles.map(asMarkdownText).join('<br>') || '—'} | ${details.join(' · ') || '—'} | ${code(hex(node.offset))} |`);
  }
  lines.push('');
}

const document = `${lines.join('\n')}\n`;
const output = new URL('../docs/QQHelper_1547_UI_Inventory.md', import.meta.url);
const args = process.argv.slice(2);
if (args.length === 1 && args[0] === '--json') {
  console.log(JSON.stringify(summarizedForms.map(({ root, nodes, ...form }) => ({
    ...form,
    className: root.className,
    name: root.name,
    nodes: nodes.map(({ children, ...node }) => ({ ...node })),
  }))));
} else if (args.length === 1 && args[0] === '--check') {
  if (readFileSync(output, 'utf8').replaceAll('\r\n', '\n') !== document) {
    throw new Error('Generated inventory differs from the Markdown checked into the workspace');
  }
  console.log(`${forms.length} DFM resources and ${controls} child components verified`);
} else if (args.length === 0) {
  writeFileSync(output, document);
  console.log(`Wrote ${fileURLToPath(output)} with ${forms.length} DFM resources and ${controls} child components`);
} else {
  throw new Error('Usage: node tools/qqhelper-dfm-inventory.mjs [--check | --json]');
}
