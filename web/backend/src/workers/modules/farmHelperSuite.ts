import type { NativeModuleContext } from '../nativeSubsystems.js';

/** The desktop farm-extension action selects its own daily switches. */
export async function runFarmHelperDaily(ctx: NativeModuleContext, includeNutrients = false) {
  const result = await ctx.runHelperDailyRules();
  if (!includeNutrients || !result.ok) return result;
  const nutrients = await ctx.runNutrientTasks();
  return { ok: !nutrients.stopped, actions: result.actions + nutrients.actions,
    summary: [result.summary, nutrients.stopped?.message || (nutrients.actions ? '领取营养液' : '')].filter(Boolean).join(' / '),
    authExpired: !!nutrients.stopped?.authExpired };
}
