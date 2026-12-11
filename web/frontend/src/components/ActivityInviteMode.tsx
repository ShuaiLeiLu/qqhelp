const modes = ['同意所有', '只限邀请', '拒绝非邀'];

export function ActivityInviteMode({label, value, disabled, onChange}: {
  label: string; value: unknown; disabled: boolean; onChange: (mode: number) => void;
}) {
  const matched = typeof value === 'number' && Number.isInteger(value) && value >= 0 && value < modes.length;
  const saved = value == null || typeof value === 'object' ? '' : String(value);
  return <label>{label} <select disabled={disabled} value={matched ? String(value) : 'saved'}
    onChange={e => onChange(Number(e.target.value))}>
    {!matched && <option value="saved" disabled>{saved}</option>}
    {modes.map((name, i) => <option key={i} value={i}>{name}</option>)}
  </select></label>;
}
