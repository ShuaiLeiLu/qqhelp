export function readActivityPlayerClient(ctx) {
    return ctx.readActivityPlayerClient?.() ?? { platform: 14, version: '' };
}
/** Native activities keep their original numeric client defaults. */
export function specialActivityClient(ctx) {
    return ctx.activityPlayerClient ?? { platform: 14, version: 1 };
}
