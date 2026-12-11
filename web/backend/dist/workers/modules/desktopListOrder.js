/** Native friend and shop rosters exchange entries immediately on finding a higher level. */
export function orderDesktopLevels(rows, levelOf) {
    for (let i = 0; i < rows.length - 1; i++) {
        for (let j = i + 1; j < rows.length; j++) {
            if ((levelOf(rows[i]) ?? 0) < (levelOf(rows[j]) ?? 0))
                [rows[i], rows[j]] = [rows[j], rows[i]];
        }
    }
    return rows;
}
