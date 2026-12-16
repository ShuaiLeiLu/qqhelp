import React from 'react';
import type { Status } from '../api';
import { formatExactNumber } from '../utils/format';
import { IconActivity, IconArchive, IconPaw, IconSprout, IconTerminal, IconUsers } from './Icons';

interface OverviewViewProps {
  status: Status;
  onOpen: (view: 'farm' | 'ranch' | 'activities' | 'friends' | 'assets' | 'logs') => void;
}

type Domain = 'farm' | 'ranch';

function domainText(status: Status, domain: Domain) {
  const value = status.workDomains?.[domain];
  if (value?.reason) return value.reason;
  const state = value?.state ?? status.state;
  if (state === 'working') return '工作中';
  if (state === 'resting') return '休息中';
  if (state === 'monitoring') return '监控中';
  if (state === 'striking') return '已罢工';
  return '空闲';
}

function domainTone(status: Status, domain: Domain) {
  const value = status.workDomains?.[domain];
  if (value?.reason) return 'striking';
  return value?.state ?? status.state ?? 'idle';
}

function onlineText(since: number | null) {
  if (!since) return '刚刚上线';
  const minutes = Math.max(0, Math.round((Date.now() - since) / 60000));
  if (minutes < 1) return '刚刚上线';
  if (minutes < 60) return `已在线 ${minutes} 分钟`;
  const hours = Math.floor(minutes / 60);
  return `已在线 ${hours} 小时 ${minutes % 60} 分`;
}

function plus(a?: number, b?: number) {
  if (a === undefined && b === undefined) return '—';
  return formatExactNumber((a ?? 0) + (b ?? 0));
}

/**
 * 账号总览：只回答「授权是否正常、两个工作域在做什么、有没有要处理的事、今天收获了多少」。
 * 只读取已有 Status，不额外请求接口；字段缺失时显示占位。
 */
export function OverviewView({ status, onOpen }: OverviewViewProps) {
  const farm = status.farm ?? ({} as Status['farm']);
  const ranch = status.ranch ?? ({} as Status['ranch']);
  const lands = farm.lands ?? [];
  const ripe = lands.filter((l) => l.ripeIn !== null && l.ripeIn !== undefined && l.ripeIn <= 0).length;
  const animals = ranch.animals ?? [];

  const alerts: Array<{ text: string; tone: 'warn' | 'danger'; view?: 'farm' | 'ranch' }> = [];
  if (status.authExpired) alerts.push({ text: 'QQ 授权已过期，请重新扫码授权。', tone: 'danger' });
  if (farm.frequencyWarning) alerts.push({ text: '农场操作频率过快，需要确认是否继续。', tone: 'warn', view: 'farm' });
  if (ranch.frequencyWarning) alerts.push({ text: '牧场操作频率过快，需要确认是否继续。', tone: 'warn', view: 'ranch' });
  if (ranch.purchaseStopWarning) alerts.push({ text: ranch.purchaseStopWarning.message, tone: 'warn', view: 'ranch' });
  if (farm.plantingStopReason) alerts.push({ text: farm.plantingStopReason, tone: 'warn', view: 'farm' });
  for (const domain of ['farm', 'ranch'] as const) {
    const reason = status.workDomains?.[domain]?.reason;
    if (reason) alerts.push({ text: `${domain === 'farm' ? '农场' : '牧场'}：${reason}`, tone: 'danger', view: domain });
  }

  const domains: Array<{ id: Domain; label: string; icon: React.ReactNode; detail: string }> = [
    {
      id: 'farm', label: '农场', icon: <IconSprout size={20} />,
      detail: lands.length ? `${lands.length} 块土地${ripe ? `，${ripe} 块已成熟` : ''}` : '等待同步菜地',
    },
    {
      id: 'ranch', label: '牧场', icon: <IconPaw size={20} />,
      detail: animals.length ? `${animals.length} 只动物` : '等待同步动物',
    },
  ];

  return (
    <div className="mac-stage-scroll mac-overview">
      <section className="mac-overview-hero">
        <div className="mac-overview-identity">
          <span className="mac-overview-avatar" aria-hidden="true">{(status.nickname || status.qq || 'Q').slice(0, 1).toUpperCase()}</span>
          <div>
            <h2>{status.nickname || status.qq}</h2>
            <p>QQ {status.qq} · {onlineText(status.onlineSince)}</p>
          </div>
        </div>
        <div className="mac-overview-growth" role="list" aria-label="工作域状态">
          {domains.map((d) => (
            <button key={d.id} type="button" role="listitem" className={`mac-overview-domain mac-overview-domain--${d.id}`} onClick={() => onOpen(d.id)}>
              <span className="mac-overview-domain-icon">{d.icon}</span>
              <span className="mac-overview-domain-copy">
                <strong>{d.label}</strong>
                <span><span className={`mac-overview-state-dot mac-overview-state-dot--${domainTone(status, d.id)}`} />{domainText(status, d.id)}</span>
              </span>
              <span className="mac-overview-domain-meta">{d.detail}</span>
            </button>
          ))}
        </div>
      </section>

      {alerts.length > 0 && (
        <section className="mac-overview-alerts" aria-label="需要处理">
          <h3>需要处理</h3>
          {alerts.map((a, i) => (
            <div key={i} className={`mac-notice mac-notice--${a.tone}`} role="status">
              <span>{a.text}</span>
              {a.view && <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => onOpen(a.view!)}>去处理</button>}
            </div>
          ))}
        </section>
      )}

      <section className="mac-overview-columns">
        <div className="mac-overview-panel">
          <div className="mac-overview-panel-head">
            <h3>今日收获</h3>
            <p>收获与帮忙合计</p>
          </div>
          <dl className="mac-overview-stats">
            <div><dt>农场经验</dt><dd>{farm.today ? plus(farm.today.harvestExp, farm.today.helpExp) : formatExactNumber(farm.todayExp)}</dd></div>
            <div><dt>农场金币</dt><dd>{farm.today ? plus(farm.today.harvestMoney, farm.today.otherMoney) : formatExactNumber(farm.todayMoney)}</dd></div>
            <div><dt>牧场经验</dt><dd>{plus(ranch.today?.harvestExp, ranch.today?.helpExp)}</dd></div>
            <div><dt>牧场金币</dt><dd>{plus(ranch.today?.harvestMoney, ranch.today?.otherMoney)}</dd></div>
          </dl>
        </div>
        <div className="mac-overview-panel mac-overview-panel--quiet">
          <div className="mac-overview-panel-head">
            <h3>最近动作</h3>
            <p>累计操作 {formatExactNumber(status.opCount)} 次</p>
          </div>
          <p className="mac-overview-last-action">{status.lastAction || '还没有动作记录'}</p>
          <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => onOpen('logs')}>
            <IconTerminal size={12} /><span>查看运行日志</span>
          </button>
        </div>
      </section>

      <section className="mac-overview-shortcuts" aria-label="常用入口">
        <button type="button" onClick={() => onOpen('activities')}><IconActivity size={16} /><span>互动活动</span></button>
        <button type="button" onClick={() => onOpen('friends')}><IconUsers size={16} /><span>好友</span></button>
        <button type="button" onClick={() => onOpen('assets')}><IconArchive size={16} /><span>背包、仓库与商店</span></button>
      </section>
    </div>
  );
}
