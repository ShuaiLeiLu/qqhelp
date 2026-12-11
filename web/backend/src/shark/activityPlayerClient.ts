import type { NativeModuleContext } from '../workers/nativeSubsystems.js';

export function readActivityPlayerClient(ctx: NativeModuleContext) {
  return ctx.readActivityPlayerClient?.() ?? { platform: 14, version: '' };
}

/** Native activities keep their original numeric client defaults. */
export function specialActivityClient(ctx: NativeModuleContext) {
  return ctx.activityPlayerClient ?? { platform: 14, version: 1 };
}
