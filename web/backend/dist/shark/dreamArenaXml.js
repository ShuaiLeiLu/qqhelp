import { existsSync, readFileSync } from 'node:fs';
import { join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { SaxesParser } from 'saxes';
export function arenaXmlReader(directory = process.env.QQHELPER_XML ?? fileURLToPath(new URL('../../../../xml/', import.meta.url))) {
    const files = new Map();
    return (file, ...path) => {
        if (file !== 'config_addon_m' && file !== 'config_cooperative')
            throw Error('未知的矿山配置');
        let node = files.get(file);
        if (!node) {
            const filename = join(directory, file + '.xml');
            if (!existsSync(filename))
                throw Error('缺少矿山数据 ' + file + '.xml');
            const root = { name: '', attributes: {}, elements: [] };
            const stack = [root];
            const parser = new SaxesParser();
            parser.on('opentag', (tag) => {
                const element = {
                    name: tag.name,
                    attributes: tag.attributes,
                    elements: [],
                };
                stack.at(-1).elements.push(element);
                stack.push(element);
            });
            parser.on('closetag', () => {
                stack.pop();
            });
            parser.write(readFileSync(filename, 'utf8')).close();
            files.set(file, root);
            node = root;
        }
        for (const part of path) {
            node = node?.elements.find((child) => typeof part === 'string'
                ? child.name === part
                : Object.entries(part).every(([k, v]) => child.attributes[k] === v));
        }
        return node;
    };
}
