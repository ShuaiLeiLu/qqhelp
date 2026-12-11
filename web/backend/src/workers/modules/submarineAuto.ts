/**
 * Compatibility re-export shim.
 * Per INV-4, deep-sea submarine automation is owned solely by `./deepSea.ts`.
 * WP-E may remove this file once `nativeSubsystems.ts` and `scheduler.ts` import from `./deepSea.js` / `./magicPoolNative.js`.
 */
export {
  AREAS,
  AUTO_GOODS,
  ITEM_OBJ,
  ORDER_UNLOCK_COIN,
  SHIPS,
  SHOP_GOODS,
  SKILL_CFG,
  decodeShopBitmask,
  fetchSubmarineSnapshot,
  isSharkSubmarineEnabled,
  resetSubmarineSession,
  runSharkSubmarine,
  runSubmarineAutoRound,
  runSubmarineSkillOp,
  withDeepSeaWorkLock,
  type AreaConfig,
  type ShipConfig,
  type ShopGoodConfig,
  type SubmarineRunResult,
} from './deepSea.js';
