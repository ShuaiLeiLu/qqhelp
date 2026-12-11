import assert from 'node:assert/strict';
import test from 'node:test';
import { RanchOperationFrequency } from '../src/workers/modules/ranchOperationFrequency.ts';

const now = 1_800_000_000;
const reply = (data = { code: 1 }) => ({ ok: true, raw: JSON.stringify(data), data, message: '' });

test('购崽和放养按原版经验文本设置上限，下次捐赠读取新标记', () => {
  for (const action of ['BuyAnimal', 'RaiseCub']) {
    const frequency = new RanchOperationFrequency();
    for (const [addExp, full] of [[0.5,true], [-0.5,false], ['0',true], ['00',false], [0,true], [null,false]]) {
      frequency.observe(action, reply({ ecode: 0, addExp }), now);
      const before = frequency.count;
      frequency.observe('MCAnimalDonate', reply({ money: 1 }), now);
      assert.equal(frequency.count - before, Number(full));
    }
  }
});

test('捐赠重试返回时才按当天上限计数，可解析的标量也进入计数', () => {
  const frequency = new RanchOperationFrequency();
  frequency.observe('BuyAnimal', reply({ addExp: 0 }), now);
  const before = frequency.count;
  frequency.observe('MCAnimalDonate', { ...reply({ ecode: -10000 }), ranchWriteReturned: false }, now);
  frequency.observe('MCAnimalDonate', { ...reply(false), ranchWriteReturned: true }, now);
  assert.equal(frequency.count, before + 1);
});

test('牧场配置的操作次数排除七项动作，训练及捐赠按上一次经验上限标记决定', () => {
  const frequency = new RanchOperationFrequency();
  const observe = (action, data) => frequency.observe(action, reply(data), now);
  for (const action of ['MCSpriteUseTool', 'ClearDejecta', 'KillMosquito', 'SaleAnimal', 'LockAnimal', 'SaleCub', 'AddFriendFood']) {
    observe(action);
  }
  observe('RaiseCub', { addExp: 1 });
  observe('MCAnimalDonate', { money: 5 });
  assert.equal(frequency.count, 0);
  observe('BuyAnimal', { addExp: '0' });
  observe('MCAnimalDonate', { money: 1 });
  observe('RaiseCub', { addExp: 4 });
  observe('MCAnimalDonate', { money: 1 });
  observe('Post', { code: 0, ecode: -7 });
  assert.equal(frequency.count, 4);
  frequency.observe('Post', { ...reply(), freqCooldownUntil: 1 }, now);
  frequency.observe('Post', { ...reply(), authExpired: true }, now);
  frequency.observe('Post', reply('无法解析'), now);
  assert.equal(frequency.count, 4);
  observe('RaiseCub', { addExp: 0 });
  frequency.observe('MCAnimalDonate', reply(), now + 86400);
  assert.equal(frequency.count, 4);
});

test('首次定时刷新只记基准，按活跃好友每百人调整门槛并在六十秒后发布', () => {
  const initial = now * 1000;
  for (const [activeFriends, operations, warns] of [[0, 900, false], [99, 901, true], [100, 1800, false], [199, 1801, true], [200, 6000, false]]) {
    const frequency = new RanchOperationFrequency();
    const read = () => frequency.observe('GetMyPasture', reply(), now);
    for (let n = 0; n < 2000; n++) read();
    frequency.timedRefresh(30, activeFriends, initial);
    assert.equal(frequency.showWarning(initial + 60_000), undefined);
    for (let n = 0; n < operations; n++) read();
    const checkedAt = initial + 30 * 60_000;
    frequency.timedRefresh(30, activeFriends, checkedAt);
    assert.equal(frequency.showWarning(checkedAt + 59_999), undefined);
    const shown = frequency.showWarning(checkedAt + 60_000);
    assert.deepEqual(shown, warns ? { id: 1, operations } : undefined);
    assert.equal(frequency.showWarning(checkedAt + 60_001), undefined);
    if (shown) {
      frequency.dismissWarning();
      assert.equal(frequency.warning, undefined);
      frequency.timedRefresh(30, activeFriends, checkedAt + 30 * 60_000);
      assert.equal(frequency.showWarning(checkedAt + 31 * 60_000), undefined);
    }
  }
});
