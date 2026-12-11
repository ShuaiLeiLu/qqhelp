import { useEffect, useRef, useState } from 'react';

export function NumericRule({raw, label, min, max, increment = 1, stepLabel, controls = true, onChange}: {
  raw: unknown; label: string; min: number; max: number; increment?: number; stepLabel?: string; controls?: boolean; onChange: (n: number | null) => void;
}) {
  const [draft, setDraft] = useState<string>();
  const inputRef = useRef<HTMLInputElement>(null);
  useEffect(() => {
    const input = inputRef.current;
    if (!input) return;
    const preventFocusedWheel = (event: WheelEvent) => {
      if (document.activeElement === input) event.preventDefault();
    };
    input.addEventListener('wheel', preventFocusedWheel, { passive: false });
    return () => input.removeEventListener('wheel', preventFocusedWheel);
  }, []);
  const bounded = (n: number) => Number.isFinite(n) ? Math.min(max, Math.max(min, n)) : null;
  const value = raw === null ? null : bounded(Number(raw));
  useEffect(() => {
    if (raw !== value) onChange(value);
  }, [raw,value,onChange]);
  const step = (delta: number) => {
    if (value !== null && (delta < 0 && value <= min || delta > 0 && value >= max)) return;
    const parsed = Number(draft ?? value);
    const digits = (String(value).split('.')[1] ?? '').length;
    onChange(bounded(Number((parsed + delta).toFixed(digits))));
    setDraft(undefined);
  };
  return <div>
    <label>{label} <input ref={inputRef} className="shark-numeric-rule" type="number" min={min} max={Number.isFinite(max) ? max : undefined} step="any"
      value={draft ?? value ?? ''} onChange={e=>{
        setDraft(e.target.value);
        onChange(bounded(e.target.valueAsNumber));
      }} onBlur={()=>setDraft(undefined)} onKeyDown={e=>{
        if (e.key === 'ArrowUp' || e.key === 'ArrowDown') {
          e.preventDefault(); step(e.key === 'ArrowUp' ? increment : -increment);
        } else if (e.key === 'Enter') setDraft(undefined);
      }}/></label>
    {controls && <>
      <button type="button" aria-label={'减少'+(stepLabel ?? label)} disabled={value !== null && value <= min} onClick={()=>step(-increment)}>−</button>
      <button type="button" aria-label={'增加'+(stepLabel ?? label)} disabled={value !== null && value >= max} onClick={()=>step(increment)}>+</button>
    </>}
  </div>;
}
