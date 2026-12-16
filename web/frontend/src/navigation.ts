/** 账号工作区里的页面。 */
export type NavView =
  | 'overview'
  | 'farm'
  | 'ranch'
  | 'system20'
  | 'activities'
  | 'friends'
  | 'assets'
  | 'logs'
  | 'settings';

export const NAV_VIEWS: readonly NavView[] = [
  'overview', 'farm', 'ranch', 'system20', 'activities', 'friends', 'assets', 'logs', 'settings',
];

/** 读取地址栏中的页面。旧链接 #main 指向总览，#dark 只切换主题。 */
export function parseHashView(hash = window.location.hash): NavView | null {
  const h = hash.replace(/^#/, '').split(/[&,]/)[0];
  if (h === 'main') return 'overview';
  return (NAV_VIEWS as readonly string[]).includes(h) ? (h as NavView) : null;
}
