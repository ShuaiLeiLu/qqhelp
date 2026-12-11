// plantEngine.jsc bytecode literals at 185776–187321.
export const timeSeedIds = new Set([6085, 6112, 6113, 6114, 6115, 6116, 6117, 6118, 6119, 6120]);

export const classicTimeSeedIds: Readonly<Partial<Record<number, readonly number[]>>> = {
  // 美食节
  5: [2, 3, 4, 5, 6, 7, 8, 9, 10, 14, 27, 37, 42, 48, 49, 50, 51, 52, 63, 65, 68, 70, 71, 77, 96, 97, 98, 99, 100, 305, 306],
  // 运输机
  6: [3, 4, 7, 10, 16, 17, 21, 22, 33, 34, 35, 37, 38, 39, 42, 48, 51, 53, 54, 55, 56, 57, 58, 60, 61,
    68, 72, 74, 75, 76, 77, 78, 79, 80, 83, 84, 85, 86, 87, 89, 90, 95, 97, 98, 210, 211, 212, 228, 251,
    253, 266, 268, 302, 304, 305, 308, 413, 747, 966, 969, 1017, 1018, 1019, 1038, 1044, 1050, 1060, 1471, 1472, 1475, 1477],
  // 加工坊
  7: [1, 4, 5, 7, 10, 11, 13, 14, 15, 16, 17, 19, 21, 22, 23, 27, 29, 33, 34, 35, 37, 38, 39, 42, 47,
    48, 49, 51, 53, 54, 56, 57, 58, 61, 68, 70, 74, 75, 76, 77, 80, 83, 84, 85, 86, 87, 89, 90, 97,
    210, 211, 212, 228, 251, 253, 266, 268, 302, 304, 305, 308, 747, 966, 969, 1017, 1018, 1019, 1038, 1044, 1050, 1471, 1472, 1475, 1477],
  // 运输机和加工坊
  8: [1, 3, 4, 5, 7, 10, 11, 13, 14, 15, 16, 17, 19, 21, 22, 23, 27, 29, 33, 34, 35, 37, 38, 39, 42,
    47, 48, 49, 51, 53, 54, 55, 56, 57, 58, 60, 61, 68, 70, 72, 74, 75, 76, 77, 78, 79, 80, 83, 84,
    85, 86, 87, 89, 90, 95, 97, 98, 210, 211, 212, 228, 251, 253, 266, 268, 302, 304, 305, 308, 413,
    747, 966, 969, 1017, 1018, 1019, 1038, 1044, 1050, 1060, 1471, 1472, 1475, 1477],
};

/** rule.vue migrates the global scheme on load. Per-land rules keep their explicit # value. */
export function migrateTimeFarmScheme(from: Record<string, unknown>, rule: Record<string, unknown>): void {
  const scheme = Number(from.time_scheme);
  if (!from.time_scheme_v2 && Number.isInteger(scheme) && scheme >= 1 && scheme <= 15)
    rule.time_scheme = String(Math.max(1, scheme - 2));
  const number = Number(rule.time_scheme);
  if (Number.isInteger(number) && number >= 1) {
    if (!from.time_scheme_v3 && number <= 13) rule.time_scheme = String(number + 2);
    else if (from.time_scheme_v3 && !from.time_scheme_v4 && number <= 14) rule.time_scheme = String(number < 3 ? number : number + 1);
  }
  rule.time_scheme_v2 = rule.time_scheme_v3 = rule.time_scheme_v4 = true;
}
