import fields from './fields.json' with { type: 'json' };
const orderedShopLists = new Set(['jingling_shop', 'jlqy_hyexc', 'jlqy_qyexc', 'month_taskexc']);
export function readFamilyRules(input) {
    const rule = {};
    for (const field of fields) {
        const value = input[field.key] ?? input['shark.rule.' + field.key];
        if (value === undefined || value === null)
            continue;
        const allowed = new Set(field.options?.map(option => option.value));
        if (field.kind === 'multi') {
            const dynamic = field.key === 'jlqy_hyexc' || field.key === 'jlqy_qyexc';
            const choices = [];
            for (const item of Array.isArray(value) ? value : []) {
                if (typeof item !== 'number' && (typeof item !== 'string' || !/^\d+$/.test(item)))
                    continue;
                const id = Number(item);
                // The packaged round compares draw, tree, and release options without coercion.
                if (dynamic ? Number.isSafeInteger(id) && id > 0 : allowed.has(id))
                    choices.push(item);
            }
            // These shops iterate saved entries in order, including a later retry of the same item.
            rule[field.key] = orderedShopLists.has(field.key) ? choices : [...new Set(choices)];
        }
        else if (field.kind === 'text') {
            // The form writes strings. Imported numeric values reach the packaged parser as numbers.
            rule[field.key] = typeof value === 'string' || typeof value === 'number' ? value : '';
        }
        else {
            const selected = Number(value);
            if (field.key === 'family_sign' && selected === 1 && allowed.has(selected) && typeof value === 'string') {
                // The ordinary sign-in branch forwards its saved value to the game.
                rule[field.key] = value;
            }
            else {
                rule[field.key] = allowed.has(selected) ? selected : 0;
            }
        }
    }
    if (input.jlqy_paid_gift === true)
        rule.jlqy_paid_gift = true;
    return rule;
}
