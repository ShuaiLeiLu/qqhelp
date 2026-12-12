import { lstatSync, realpathSync } from 'node:fs';
import { basename, dirname, join } from 'node:path';

/** Only known, single-component files inside a real QQ directory can be read. */
export function desktopAccountFile(root: string, qq: string, filename: string): string {
  if (!/^[1-9][0-9]*$/.test(qq) || basename(filename) !== filename || filename === '.' || filename === '..') {
    throw new Error('原版账号文件路径无效。');
  }
  const base = realpathSync(root);
  const directory = join(base, qq);
  const account = lstatSync(directory);
  if (!account.isDirectory() || account.isSymbolicLink() || dirname(realpathSync(directory)) !== base) {
    throw new Error('原版账号目录无效。');
  }
  const file = join(directory, filename);
  const stat = lstatSync(file);
  if (!stat.isFile() || stat.isSymbolicLink() || dirname(realpathSync(file)) !== directory) {
    throw new Error('原版账号文件无效。');
  }
  return file;
}
