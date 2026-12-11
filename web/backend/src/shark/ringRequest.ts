import type { NativeModuleContext } from '../workers/nativeSubsystems.js';
import { TOMATO_PLUGIN } from './tomatoRoster.js';
import { isRingPluginId } from './ringRoster.js';

// The 6.2.7 host attempts indices 0..retryCount, including both endpoints.
export const declaredActivityQueryAttempts = 4;
export function activityQueryAttempts(plugin: string): 3 | 4 {
  return plugin === TOMATO_PLUGIN || isRingPluginId(plugin) ? declaredActivityQueryAttempts : 3;
}

/** delayRequest waits once before handing a request with retryCount to the host. */
export async function ringRequest(ctx: NativeModuleContext, path: string, fields: Record<string, string | number>, read: boolean) {
  await new Promise(resolve => setTimeout(resolve, 2000));
  return ctx.cgi.callShark('nc', path, fields, read ? declaredActivityQueryAttempts : 1);
}
