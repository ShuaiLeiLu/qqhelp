import { desktopTextOrder } from './desktopTextOrder';

const numericText = /^(?:-?\d+(?:\.\d+)?|-\.\d+)$/;
type DateField = 'year' | 'month' | 'day';

function desktopDatePattern() {
  const parts = new Intl.DateTimeFormat(undefined, {
    year: 'numeric', month: 'numeric', day: 'numeric', calendar: 'gregory', numberingSystem: 'latn',
  }).formatToParts(new Date(2026, 10, 22));
  const fields = parts.map(part => part.type).filter((type): type is DateField =>
    type === 'year' || type === 'month' || type === 'day');
  const literal = (index: number) => parts[index]?.type === 'literal'
    ? parts[index].value.replace(/[\u200e\u200f\u061c]/g, '') : '';
  const first = literal(1);
  const second = literal(3);
  const suffix = literal(5);
  const separator = first.replace(/ /g, '');
  if (fields.length === 3 && (parts.length === 5 || parts.length === 6)
    && /^[./-]$/.test(separator) && second.replace(/ /g, '') === separator
    && (!suffix || suffix === separator)) {
    return { fields, separator, first, second, suffix };
  }
  return { fields: ['year', 'month', 'day'] as DateField[], separator: '/', first: '/', second: '/', suffix: '' };
}

const { fields, separator, first, second, suffix } = desktopDatePattern();
const shortDate = new RegExp(`^ *(\\d+) *[${separator}] *(\\d+)(?: *[${separator}] *(\\d+))?`);

export function formatDesktopListDate(year: string, month: string, day: string): string {
  const values = { year, month, day };
  return values[fields[0]] + first + values[fields[1]] + second + values[fields[2]] + suffix;
}
const clock = /^ *(?:(AM|PM|上午|下午) *)?(\d+)(?: *: *(\d+)(?: *: *(\d+)(?: *\. *(\d+))?)?)? *(AM|PM|上午|下午)? */i;
const millisecondsPerDay = 86_400_000;
const delphiEpoch = Date.UTC(1899, 11, 30);

function desktopTimeValue(value: string, afterDate: boolean): number | undefined {
  const match = clock.exec(value);
  if (!match) return undefined;
  const [text, before, hour, minute, second, fraction, after] = match;
  const rest = value.slice(text.length);
  // The Delphi parser requires the whole string only when parsing a time without a date.
  if ((!afterDate && (rest || (before && after))) || (!minute && /^ *:/.test(rest))
    || (minute && !second && /^ *:/.test(rest)) || (second && !fraction && /^ *\./.test(rest))) return undefined;

  let hours = Number(hour);
  const minutes = Number(minute ?? 0);
  const seconds = Number(second ?? 0);
  const milliseconds = Number(fraction ?? 0);
  const period = (before ?? after)?.toUpperCase();
  if (period) {
    if (hours < 1 || hours > 12) return undefined;
    hours = hours % 12 + (period === 'PM' || period === '下午' ? 12 : 0);
  }
  if (hours > 23 || minutes > 59 || seconds > 59 || milliseconds > 999) return undefined;
  return ((hours * 60 + minutes) * 60 + seconds) * 1000 + milliseconds;
}

function desktopDateValue(value: string): number | undefined {
  const match = shortDate.exec(value);
  if (!match) return desktopTimeValue(value, false);

  const [text, first, second, third] = match;
  const tail = value.slice(text.length);
  const remainder = tail.replace(/^ */, '');
  if (!third && remainder.startsWith(separator)) return undefined;

  const currentYear = new Date().getFullYear();
  const dateFields = third ? fields : fields.filter(field => field !== 'year');
  const components = { year: String(currentYear), month: '', day: '' };
  const tokens = [first, second, third];
  dateFields.forEach((field, index) => { components[field] = tokens[index]; });
  let year = Number(components.year);
  if (third && components.year.length < 3) {
    const windowStart = currentYear - 50;
    year += Math.floor(windowStart / 100) * 100;
    if (year < windowStart) year += 100;
  }
  const month = Number(components.month);
  const day = Number(components.day);
  if (year < 1 || year > 9999) return undefined;

  const date = new Date(0);
  date.setUTCFullYear(year, month - 1, day);
  if (date.getUTCFullYear() !== year || date.getUTCMonth() !== month - 1 || date.getUTCDate() !== day) return undefined;

  const timeText = remainder.startsWith(separator) ? remainder.slice(1).replace(/^ */, '') : remainder;
  const time = timeText ? desktopTimeValue(timeText, true) : 0;
  if (time === undefined) return undefined;
  const days = (date.getTime() - delphiEpoch) / millisecondsPerDay;
  return days * millisecondsPerDay + (days < 0 ? -time : time);
}

/** Compare Win32 numeric text, regional short dates and times, then unsigned CP936 bytes. */
export function compareDesktopListValues(left: string, right: string): number {
  const trimAnsi = (value: string) => value.replace(/^[\x00-\x20]+|[\x00-\x20]+$/g, '');
  const leftNumber = trimAnsi(left);
  const rightNumber = trimAnsi(right);
  if (numericText.test(leftNumber) && numericText.test(rightNumber)) {
    const a = Number(leftNumber);
    const b = Number(rightNumber);
    return a === b ? 0 : a < b ? -1 : 1;
  }
  const aDate = desktopDateValue(left);
  const bDate = desktopDateValue(right);
  if (aDate !== undefined && bDate !== undefined) return aDate - bDate;
  const a = desktopTextOrder(left);
  const b = desktopTextOrder(right);
  return a === b ? 0 : a < b ? -1 : 1;
}
