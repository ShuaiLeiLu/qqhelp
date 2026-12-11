import { useEffect, useState } from 'react';
import type { FriendListTiming } from '../api';

export function friendListTime(timing: FriendListTiming | undefined, serverTime: number) {
  const remaining = timing?.at == null ? -Infinity : timing.at * 1000 - serverTime;
  if (!timing || remaining <= 0) return { text: timing?.whenDue ?? '=', pending: remaining === 0 };
  const seconds = Math.floor(remaining / 1000);
  const parts = [Math.floor(seconds / 3600), Math.floor(seconds / 60) % 60, seconds % 60];
  const text = parts.map(part => String(part).padStart(2, '0')).join(':') + (timing.suffix ?? '');
  return { text, pending: true };
}

export function ranchDayFromMilliseconds(time: number): number {
  const local = time / 1000 + 28800;
  return 25569 + Math.trunc(local / 86400) + (local % 86400) / 86400;
}

const ranchDateFormat = new Intl.DateTimeFormat('sv-SE', { timeZone: 'UTC', year: 'numeric', month: '2-digit',
  day: '2-digit', hour: '2-digit', minute: '2-digit', second: '2-digit', hourCycle: 'h23' });

/** The stored Delphi day already includes the pasture's eight-hour offset. */
export function ranchDateText(time?: number, storedDay?: number): string {
  if (time === undefined) return '';
  const day = storedDay ?? ranchDayFromMilliseconds(time);
  if (!(day > 0)) return '';
  const whole = Math.floor(day);
  const milliseconds = (whole - 25569) * 86400000 + Math.round((day - whole) * 86400000);
  return Math.abs(milliseconds) <= 8.64e15 ? ranchDateFormat.format(milliseconds) : '';
}

/** 0x6ccc0c computes whole hours, minutes and seconds independently from two Delphi dates. */
export function ranchCountdown(stageDay: number, serverTime: number): string | undefined {
  const nowDay = ranchDayFromMilliseconds(serverTime);
  if (stageDay <= nowDay) return;
  const days = stageDay - nowDay;
  const hours = Math.trunc(days * 24) | 0;
  const totalMinutes = Math.trunc(days * 1440) | 0;
  const minutes = (totalMinutes - Math.imul(hours, 60)) | 0;
  const seconds = (Math.trunc(days * 86400) - Math.imul(totalMinutes, 60)) | 0;
  return [hours, minutes, seconds].map(n => (n < 0 ? '-' : '') + String(Math.abs(n)).padStart(2, '0')).join(':');
}

export function useFriendListClock(serverTime: number, enabled: boolean) {
  const [sample, setSample] = useState({ serverTime, now: serverTime });
  useEffect(() => {
    if (!enabled) return;
    const sampledAt = performance.now();
    setSample({ serverTime, now: serverTime });
    const timer = window.setInterval(() => {
      setSample({ serverTime, now: serverTime + Math.floor((performance.now() - sampledAt) / 1000) * 1000 });
    }, 1000);
    return () => window.clearInterval(timer);
  }, [serverTime, enabled]);
  return enabled && sample.serverTime === serverTime ? sample.now : serverTime;
}
