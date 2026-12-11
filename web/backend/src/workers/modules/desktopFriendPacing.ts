import type { FarmOptions } from '../../config.js';

type RosterRestOptions = Pick<FarmOptions, 'scanFriendRest' | 'scanFriendEvery' | 'scanFriendRestHigh'>;

/** Login traversals at 0x6fe1cf and 0x6a5fc8 rest before the next roster row. */
export function desktopRosterRestSeconds(options: RosterRestOptions, dispatched: number): number {
  const { scanFriendRest, scanFriendEvery, scanFriendRestHigh } = options;
  if (!scanFriendRest || scanFriendEvery <= 0 || dispatched === 0 || dispatched % scanFriendEvery !== 0) return 0;
  // Delphi Random excludes the upper bound. The lower bound is fixed at 15 seconds.
  return 15 + Math.floor(Math.random() * Math.max(0, scanFriendRestHigh - 15));
}
