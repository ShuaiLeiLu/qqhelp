export const DEFAULT_BOSS_KEY = 'Ctrl+Alt+Q';

const modifiers = ['Ctrl', 'Alt', 'Shift'] as const;
const desktopKeyNames = new Map(Object.entries({
  esc: 'escape', bksp: 'backspace', pgup: 'pageup', pgdn: 'pagedown', ins: 'insert', del: 'delete',
  left: 'arrowleft', up: 'arrowup', right: 'arrowright', down: 'arrowdown',
}));

function keyName(key: string) {
  if (key === ' ') return 'space';
  const name = key.toLowerCase();
  return desktopKeyNames.get(name) ?? name;
}

function activeModifiers(event: KeyboardEvent) {
  const pressed = [event.ctrlKey, event.altKey, event.shiftKey];
  return modifiers.filter((_, index) => pressed[index]);
}

function eventKey(event: KeyboardEvent) {
  if (event.shiftKey && /^Digit[0-9]$/.test(event.code)) return event.code.slice(-1);
  return keyName(event.key);
}

export function recordBossKey(event: KeyboardEvent): string | null {
  const active = activeModifiers(event);
  if (!active.length || event.metaKey || event.isComposing || event.getModifierState('AltGraph')) return null;
  const key = eventKey(event);
  if (!/^(?:[a-z0-9]|f(?:[1-9]|1[0-2])|arrow(?:up|down|left|right)|insert|delete|home|end|pageup|pagedown|space)$/.test(key)) {
    return null;
  }
  const label = key.length === 1 || /^f\d/.test(key) ? key.toUpperCase() : event.key === ' ' ? 'Space' : event.key;
  return [...active, label].join('+');
}

export function matchesBossKey(value: string, event: KeyboardEvent): boolean {
  if (event.defaultPrevented || event.repeat || event.metaKey || event.isComposing || event.getModifierState('AltGraph')) {
    return false;
  }
  const keys = value.toLowerCase().split('+').map((key) => key.trim() === 'control' ? 'ctrl' : key.trim());
  const active = activeModifiers(event);
  const expected = modifiers.filter((modifier) => keys.includes(modifier.toLowerCase()));
  const key = keyName(keys.find((part) => part && !modifiers.some((modifier) => modifier.toLowerCase() === part)) ?? '');
  const target = event.target;
  if (!expected.length && target instanceof Element && target.closest('input, textarea, select, [contenteditable="true"]')) {
    return false;
  }
  return Boolean(key) && active.length === expected.length && active.every((modifier) => expected.includes(modifier))
    && (eventKey(event) === key || keyName(event.key) === key);
}
