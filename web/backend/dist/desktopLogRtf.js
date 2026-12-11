import iconv from 'iconv-lite';
const charsetCodePages = new Map([
    [77, 10000], [128, 932], [129, 949], [130, 1361], [134, 936], [136, 950],
    [161, 1253], [162, 1254], [163, 1258], [177, 1255], [178, 1256],
    [186, 1257], [204, 1251], [222, 874], [238, 1250], [255, 437],
]);
const omittedDestinations = new Set([
    'fonttbl', 'colortbl', 'stylesheet', 'info', 'pict', 'object', 'datastore', 'themedata',
    'filetbl', 'listtable', 'listoverridetable', 'header', 'footer', 'footnote', 'fldinst',
]);
const textSymbols = new Map([['~', '\u00a0'], ['-', '\u00ad'], ['_', '\u2011']]);
const textWords = new Map([
    ['emdash', '\u2014'], ['endash', '\u2013'], ['bullet', '\u2022'], ['lquote', '\u2018'],
    ['rquote', '\u2019'], ['ldblquote', '\u201c'], ['rdblquote', '\u201d'], ['tab', '\t'],
]);
function numberArgument(text, word) {
    const value = new RegExp(`\\\\${word}(\\d+)\\b`, 'i').exec(text)?.[1];
    return value === undefined ? undefined : Number(value);
}
/** Reads visible text and character formatting from the RichEdit streams saved by the desktop tool. */
export function readDesktopLogRtf(bytes) {
    const source = bytes.toString('latin1').replace(/^\xef\xbb\xbf/, '');
    if (!/^\{\\u?rtf1\b/.test(source))
        throw new Error('原版富文本日志头无效。');
    const header = source.slice(0, source.indexOf('\\pard') === -1 ? source.length : source.indexOf('\\pard'));
    const defaultCodePage = numberArgument(header, 'ansicpg') ?? 1252;
    const defaultFont = numberArgument(header, 'deff') ?? 0;
    const fonts = new Map();
    const fontTable = /\{\\fonttbl\b((?:[^{}]|\{[^{}]*\})*)}/i.exec(header)?.[1];
    for (const font of fontTable?.split(';') ?? []) {
        const id = numberArgument(font, 'f');
        const charset = numberArgument(font, 'fcharset');
        if (id === undefined)
            continue;
        const codePage = numberArgument(font, 'cpg') ?? (charset === undefined ? undefined : charsetCodePages.get(charset));
        if (codePage)
            fonts.set(id, codePage);
    }
    const colorTable = /\{\\colortbl\b([^{}]*)}/i.exec(header)?.[1];
    const palette = colorTable?.split(';').map((entry) => {
        if (!/\\(?:red|green|blue)\d/i.test(entry))
            return;
        const channels = ['red', 'green', 'blue'].map((name) => numberArgument(entry, name) ?? 0);
        if (channels.some((value) => value > 255))
            return;
        return `#${channels.map((value) => value.toString(16).padStart(2, '0')).join('')}`;
    });
    const plain = { font: defaultFont, color: undefined, bold: false, italic: false, underline: false };
    let state = { ...plain, omitted: false, fallbackLength: 1 };
    const stack = [];
    const lines = [[]];
    let fallback = 0;
    let pendingBytes = '';
    function append(text) {
        if (!text || state.omitted)
            return;
        const runs = lines[lines.length - 1];
        const last = runs.at(-1);
        const { color, bold, italic, underline } = state;
        if (last && last.color === color && last.bold === bold && last.italic === italic && last.underline === underline) {
            last.text += text;
        }
        else {
            runs.push({ text, color, bold, italic, underline });
        }
    }
    function flush() {
        if (!pendingBytes)
            return;
        const codePage = fonts.get(state.font) ?? defaultCodePage;
        const encoding = codePage === 65001 ? 'utf8' : `cp${codePage}`;
        const text = /^[\x00-\x7f]*$/.test(pendingBytes) ? pendingBytes : iconv.decode(Buffer.from(pendingBytes, 'latin1'), encoding);
        append(text);
        pendingBytes = '';
    }
    function ansi(text) {
        const count = Math.min(fallback, text.length);
        fallback -= count;
        if (!state.omitted)
            pendingBytes += text.slice(count);
    }
    const tokens = /\\'([\da-f]{2})|\\([a-z]+)(-?\d+)? ?|\\([^\r\n])|([{}])|([^\r\n\\{}]+)/gi;
    let token;
    while ((token = tokens.exec(source))) {
        const [, hex, word, argument, symbol, brace, text] = token;
        if (hex !== undefined) {
            ansi(String.fromCharCode(Number.parseInt(hex, 16)));
        }
        else if (text !== undefined) {
            ansi(text);
        }
        else if (symbol && '\\{}'.includes(symbol)) {
            ansi(symbol);
        }
        else {
            flush();
            const value = argument === undefined ? undefined : Number(argument);
            if (brace === '{') {
                stack.push(state);
                state = { ...state };
            }
            else if (brace === '}') {
                state = stack.pop() ?? state;
                if (!stack.length)
                    break;
            }
            else if (word === 'bin' && value !== undefined) {
                if (value < 0 || value > source.length - tokens.lastIndex)
                    throw new Error('原版富文本日志的二进制段不完整。');
                tokens.lastIndex += value;
            }
            else if (symbol === '*' || (word && omittedDestinations.has(word))) {
                state.omitted = true;
            }
            else if (!state.omitted) {
                switch (word) {
                    case 'f':
                        state.font = value ?? defaultFont;
                        break;
                    case 'cf':
                        state.color = palette?.[value ?? 0];
                        break;
                    case 'b':
                        state.bold = value !== 0;
                        break;
                    case 'i':
                        state.italic = value !== 0;
                        break;
                    case 'ul':
                        state.underline = value !== 0;
                        break;
                    case 'ulnone':
                        state.underline = false;
                        break;
                    case 'plain':
                        Object.assign(state, plain);
                        break;
                    case 'uc':
                        state.fallbackLength = Math.max(0, value ?? 1);
                        break;
                    case 'u':
                        if (value !== undefined)
                            append(String.fromCharCode(value & 0xffff));
                        fallback = state.fallbackLength;
                        break;
                    case 'par':
                    case 'line':
                        lines.push([]);
                        break;
                    default: {
                        const character = word ? textWords.get(word) : textSymbols.get(symbol);
                        if (character && fallback > 0)
                            fallback--;
                        else if (character)
                            append(character);
                    }
                }
            }
        }
    }
    if (stack.length)
        throw new Error('原版富文本日志尚未写完。');
    if (!lines.at(-1)?.length)
        lines.pop();
    return lines;
}
