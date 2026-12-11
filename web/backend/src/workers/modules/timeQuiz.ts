import { httpReq } from '../../httpx.js';
import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { experienceInteger } from '../experience.js';
import { DesktopPublicSite, desktopPublicSite, type DesktopPublicHost } from './desktopPublicHosts.js';
import { timeYardBlocked, timeYardReply } from './timeYard.js';

const POLL_INTERVAL_SECONDS = 8 * 60 * 60;

function quizOption(value: unknown): number | undefined {
  const option = experienceInteger(value);
  if (option !== undefined && option >= 1 && option <= 4) return option;
}

function quizReply(reply: CgiReply) {
  const data = timeYardReply(reply);
  // Both NPC endpoints compare the text getter with the literal "0".
  if (data?.ecode === 0 || data?.ecode === '0') return data;
}

interface TimeQuizAnswer {
  option: number;
  report: (feedback: number) => Promise<void>;
}

export class TimeQuizAnswerService {
  constructor(private readonly request = httpReq, private readonly site = new DesktopPublicSite()) {}

  async lookup(title: string): Promise<TimeQuizAnswer | undefined> {
    return this.site.read(async host => {
      const reply = await this.post(host, title);
      const option = reply.ok ? quizOption((await reply.text()).trim()) : undefined;
      if (option !== undefined) return { option, report: (feedback: number) => this.report(title, feedback, host) };
    });
  }

  async report(title: string, feedback: number, host = this.site.current): Promise<void> {
    try { await this.post(host, title, feedback); }
    catch { /* Feedback is attempted once for the confirmed result. */ }
  }

  /** 0x6dcf90 sends n={t} for lookup and n={t,a} for the signed result. */
  private post(host: DesktopPublicHost, title: string, feedback?: number) {
    const body = new URLSearchParams({ n: JSON.stringify({ t: title, a: feedback }) }).toString();
    return this.request(`http://${host}/tsnpc.php?r=${Math.random()}`, {
      method: 'POST', headers: { 'Content-Type': 'application/x-www-form-urlencoded' }, body,
      allowedHosts: [host], followRedirects: false, maxBodyBytes: 256, timeoutMs: 3_000,
    });
  }
}

interface TimeQuizCycle {
  cgi: Pick<CgiClient, 'callNC' | 'callNCOnce'>;
  now: number;
  onAction: (message: string) => void;
  active?: () => boolean;
}

export class DesktopTimeQuiz {
  private attempt?: { at: number };
  private reportedFinished = false;

  constructor(private readonly answers: Pick<TimeQuizAnswerService, 'lookup' | 'report'> = new TimeQuizAnswerService(undefined, desktopPublicSite)) {}

  reset(): void {
    this.attempt = undefined;
    this.reportedFinished = false;
  }

  async run({ cgi, now, onAction, active = () => true }: TimeQuizCycle): Promise<CgiReply | undefined> {
    // 0x74b4c6–0x74b50d records the polling time before reading the question.
    if (!active() || (this.attempt && Math.abs(now - this.attempt.at) < POLL_INTERVAL_SECONDS)) return;
    const attempt = { at: now };
    this.attempt = attempt;
    const read = await cgi.callNC('NCTimeAskNPC', { appid: 353 });
    if (this.attempt !== attempt) return;
    if (timeYardBlocked(read)) return read;
    if (!active()) return;
    const state = quizReply(read);
    const question = state?.qinfo as Record<string, unknown> | undefined;
    const title = question?.title;
    if (!state || typeof title !== 'string' || !title.trim()) return;

    if (state.fin === true || (experienceInteger(state.fin) ?? 0) !== 0) {
      if (this.reportedFinished) return;
      this.reportedFinished = true;
      const option = quizOption(state.opt);
      const result = experienceInteger(state.result);
      if (option && result !== undefined && (result === 1 || result < 0)) {
        await this.answers.report(title, result < 0 ? -option : option);
      }
      return;
    }

    const choice = await this.answers.lookup(title);
    const option = quizOption(choice?.option);
    if (!choice || !option || this.attempt !== attempt || !active()) return;
    const answer = await cgi.callNCOnce('NCTimeAnswerNPC', { appid: 353, opt: option });
    if (this.attempt !== attempt) return;
    if (timeYardBlocked(answer)) return answer;
    if (!active()) return;
    const data = quizReply(answer);
    const result = experienceInteger(data?.result);
    if (result === undefined) return;
    await choice.report(result < 0 ? -option : option);
    if (result < 0 || this.attempt !== attempt || !active()) return;

    const rewards = Array.isArray(data?.pkg) ? data.pkg.flatMap((item) => {
      if (!item || typeof item !== 'object' || Array.isArray(item)) return [];
      const name = typeof item.name === 'string' ? item.name : '';
      const amount = typeof item.num === 'string' || typeof item.num === 'number' ? item.num : '';
      return [`${name}×${amount} `];
    }) : [];
    onAction(`在时光农场NPC答题获得奖励：${rewards.join('')}`);
  }
}
