import React from 'react';

export interface SpriteRankRewardInfo {
  exp: string;
  gold: string;
  popularity: string;
}

export interface SpriteRankBadgeProps {
  spriteRank?: number;
  spriteYesterdayRank?: string | null;
  spriteRankReward?: SpriteRankRewardInfo | null;
  spriteCount?: number;
  compact?: boolean;
}

function normalizeDecimalText(value: string | null | undefined): string | null {
  if (typeof value !== 'string') return null;
  const trimmed = value.trim();
  return trimmed.length > 0 ? trimmed : null;
}

function formatCurrentRank(rank: number | undefined): { text: string; tone: 'accent' | 'muted' } {
  if (rank === undefined) return { text: '未同步', tone: 'muted' };
  if (rank > 0) return { text: `第 ${rank} 名`, tone: 'accent' };
  return { text: '未上榜', tone: 'muted' };
}

function formatYesterdayRank(rank: string | null): string | null {
  if (rank === null) return null;
  return rank === '0' ? '未上榜' : `第 ${rank} 名`;
}

/**
 * 纯原生精灵花园榜位回显组件：
 * - 当前榜位（spriteRank：第 N 名 / 未上榜 / 未同步）
 * - 昨日名次（spriteYesterdayRank：保留完整 64 位十进制文本防截断）
 * - 昨日结算奖励（spriteRankReward.exp / gold / popularity：完整 64 位十进制文本防截断）
 */
export function SpriteRankBadge({
  spriteRank,
  spriteYesterdayRank,
  spriteRankReward,
  spriteCount,
  compact = false,
}: SpriteRankBadgeProps) {
  const current = formatCurrentRank(spriteRank);
  const yesterday = formatYesterdayRank(normalizeDecimalText(spriteYesterdayRank));
  const reward = spriteRankReward && (
    normalizeDecimalText(spriteRankReward.exp) !== null
    || normalizeDecimalText(spriteRankReward.gold) !== null
    || normalizeDecimalText(spriteRankReward.popularity) !== null
  )
    ? {
        exp: normalizeDecimalText(spriteRankReward.exp) ?? '0',
        gold: normalizeDecimalText(spriteRankReward.gold) ?? '0',
        popularity: normalizeDecimalText(spriteRankReward.popularity) ?? '0',
      }
    : null;

  if (compact) {
    return (
      <span className="tabular" data-testid="sprite-rank-badge" aria-label="精灵花园榜位">
        {spriteCount !== undefined ? `${spriteCount} 只精灵 · ` : ''}
        <span>当前榜位：{current.text}</span>
        {yesterday !== null && <span> · 昨日名次：{yesterday}</span>}
        {reward && (
          <span>
            {' · 昨日奖励：经验+'}
            {reward.exp}
            {' 金钻+'}
            {reward.gold}
            {' 人气+'}
            {reward.popularity}
          </span>
        )}
      </span>
    );
  }

  return (
    <div
      className="mac-subbar"
      role="status"
      aria-label="精灵花园榜位信息"
      data-testid="sprite-rank-badge"
      style={{ flexWrap: 'wrap', gap: 8 }}
    >
      <div className="mac-subbar-group" style={{ gap: 8, flexWrap: 'wrap' }}>
        {spriteCount !== undefined && (
          <span className="mac-badge tabular" data-testid="sprite-count">
            精灵数量：{spriteCount} 只
          </span>
        )}
        <span
          className={`mac-badge tabular${current.tone === 'accent' ? ' mac-badge--accent' : ''}`}
          data-testid="sprite-current-rank"
        >
          当前榜位：{current.text}
        </span>
        {yesterday !== null && (
          <span className="mac-badge tabular" data-testid="sprite-yesterday-rank">
            昨日名次：{yesterday}
          </span>
        )}
        {reward && (
          <span className="mac-badge tabular" data-testid="sprite-rank-reward">
            昨日结算奖励：经验 +{reward.exp} · 金钻 +{reward.gold} · 人气 +{reward.popularity}
          </span>
        )}
      </div>
    </div>
  );
}
