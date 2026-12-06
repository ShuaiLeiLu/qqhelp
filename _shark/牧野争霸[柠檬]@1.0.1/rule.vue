<script setup>
import { inject, onMounted, ref, watch, computed } from 'vue';
import { ElMessage } from 'element-plus';

const shark = inject('shark');

/* ============================================================
 * 0. 屏幕宽度响应式：窄屏下 label 放到顶部，不挤压内容区
 * ============================================================ */
const isMobile = ref(false);
function detectScreen() {
  isMobile.value = (typeof window !== 'undefined' && window.innerWidth < 600);
}

/* ============================================================
 * 一、商店选项（内联）
 * ============================================================ */
const shops = [
  {
    ruleKey: 'zxtc_exc',
    name: '紫霄天藏',
    goods: [
      { name: '牧野背景(30天)x1(价1200,限1)', value: 1 },
      { name: '牧野争霸房子x1(价960,限1)', value: 2 },
      { name: '牧野争霸矿山x1(价960,限1)', value: 3 },
      { name: '牧野争霸魔法池x1(价960,限1)', value: 4 },
      { name: '牧野争霸小摊x1(价480,限1)', value: 5 },
      { name: '牧野争霸狗窝x1(价480,限1)', value: 6 },
      { name: '牧野争霸码头x1(价480,限1)', value: 7 },
      { name: '牧野争霸加工坊x1(价240,限1)', value: 8 },
      { name: '天命种子x5(价140,限20)', value: 9 },
      { name: '特级强力碎片x5(价210,限20)', value: 10 },
      { name: '家族科技点x200(价60,限5)', value: 11 },
      { name: '高级忘尘丹x1(价1400,限1)', value: 12 },
      { name: '特级忘尘丹x1(价5250,限1)', value: 13 }
    ]
  },
  {
    ruleKey: 'xgmg_exc',
    name: '玄光秘阁',
    goods: [
      { name: '天命种子x5(价160,限20)', value: 1 },
      { name: '特级强力碎片x5(价240,限20)', value: 2 },
      { name: '家族科技点x200(价70,限5)', value: 3 },
      { name: '神奇绿液x10(价80,限5)', value: 4 },
      { name: '特级体力碎片x5(价160,限20)', value: 5 },
      { name: '仙铸灵粹x1(价80,限10)', value: 6 },
      { name: '特级技能选择包x10(价400,限10)', value: 7 },
      { name: '星星石x100(价800,限10)', value: 8 },
      { name: '高级忘尘丹x1(价1600,限1)', value: 9 },
      { name: '特级忘尘丹x1(价6000,限1)', value: 10 },
      { name: '淬灵石x10(价160,限5)', value: 11 }
    ]
  },
  {
    ruleKey: 'qmbz_exc',
    name: '青冥宝斋',
    goods: [
      { name: '云庐背景(30天)x1(价400,限1)', value: 1 },
      { name: '云庐竹隐房子x1(价320,限1)', value: 2 },
      { name: '云庐竹隐矿山x1(价320,限1)', value: 3 },
      { name: '云庐竹隐魔法池x1(价320,限1)', value: 4 },
      { name: '云庐竹隐小摊x1(价160,限1)', value: 5 },
      { name: '云庐竹隐狗窝x1(价160,限1)', value: 6 },
      { name: '云庐竹隐码头x1(价160,限1)', value: 7 },
      { name: '云庐竹隐加工坊x1(价80,限1)', value: 8 },
      { name: '神奇绿液x10(价100,限10)', value: 9 },
      { name: '家族科技点x100(价45,限10)', value: 10 },
      { name: '神兽材料随机包x10(价60,限10)', value: 11 },
      { name: '特级技能选择包x5(价225,限10)', value: 12 },
      { name: '天命种子x5(价180,限20)', value: 13 },
      { name: '特级体力种子x5(价180,限20)', value: 14 },
      { name: '特级经验种子x5(价180,限20)', value: 15 },
      { name: '高级洗练种子x5(价180,限20)', value: 16 },
      { name: '星星石x10(价90,限10)', value: 17 },
      { name: '速度种子x5(价110,限10)', value: 18 },
      { name: '仙铸灵粹x1(价90,限10)', value: 19 },
      { name: '普通忘尘丹x1(价90,限10)', value: 20 },
      { name: '高级忘尘丹x1(价1800,限1)', value: 21 },
      { name: '淬灵石x10(价200,限20)', value: 22 }
    ]
  }
];

/* ============================================================
 * 二、守卫 + 言灵选择
 * ============================================================ */
const TEAM_MAX = 3;
const HERO_MAX = 13;
const ROW_SIZE = 5;

const heroList = ref([]);
const yanlingList = ref([]);     // ★ 言灵列表
const loadingHero = ref(false);
const loadingYanling = ref(false);
const loadingImport = ref(false);
const teamSelections = ref({ 1: [], 2: [], 3: [] });
const activeCollapse = ref([]);

const hasAnySelected = computed(() =>
  (teamSelections.value[1] || []).length > 0 ||
  (teamSelections.value[2] || []).length > 0 ||
  (teamSelections.value[3] || []).length > 0
);

function parseTeamRule(val) {
  const s = String(val ?? '0');
  if (!s || s === '0') return [];
  return s.split(/[ .,;，；]+/).map(Number).filter(n => n !== 0);
}

function writeTeamRule() {
  for (let i = 1; i <= TEAM_MAX; i++) {
    const arr = teamSelections.value[i] || [];
    shark.rule['team' + i] = arr.length > 0 ? arr.join(',') : '0';
  }
}

/* ============================================================
 * 言灵：每队一个下拉；已选言灵跨队去重
 * ============================================================ */
const optionsPerTeamYanling = computed(() => {
  const out = { 1: [], 2: [], 3: [] };
  for (let t = 1; t <= TEAM_MAX; t++) {
    const own = Number(shark.rule['yanling' + t] || 0);
    const selectedElsewhere = new Set();
    for (let o = 1; o <= TEAM_MAX; o++) {
      if (o === t) continue;
      const v = Number(shark.rule['yanling' + o] || 0);
      if (v > 0) selectedElsewhere.add(v);
    }
    out[t] = yanlingList.value.filter((y) => {
      if (y.yanlingId === own) return true;           // 自己已选的始终保留
      if (selectedElsewhere.has(y.yanlingId)) return false;  // 其他队已选的隐藏
      return true;
    });
  }
  return out;
});

function yanlingLabel(y) {
  const stars = y.star > 0 ? '★'.repeat(Math.min(y.star, 5)) : '无星';
  return `${y.name} [${stars}] Lv.${y.level}`;
}

// 已选中言灵名（用于队伍头部展示）
function selectedYanlingName(teamIdx) {
  const id = Number(shark.rule['yanling' + teamIdx] || 0);
  if (!id) return '';
  const hit = yanlingList.value.find((y) => y.yanlingId === id);
  return hit ? hit.name : `言灵${id}`;
}

async function loadYanlingList() {
  loadingYanling.value = true;
  try {
    const res = await shark.invoke('getShowData', { functionName: 'getYanlingList' });
    if (res?.ecode === 0 && Array.isArray(res.yanlings)) {
      yanlingList.value = res.yanlings;
      return true;
    } else {
      ElMessage.error({ message: res?.direction || '拉取言灵失败', duration: 2000 });
      return false;
    }
  } catch (e) {
    ElMessage.error({ message: '拉取言灵异常：' + e, duration: 2000 });
    return false;
  } finally {
    loadingYanling.value = false;
  }
}

/* ============================================================
 * 三、守卫列表加载 / 导入
 * ============================================================ */
async function loadHeroList() {
  loadingHero.value = true;
  try {
    const res = await shark.invoke('getShowData', { functionName: 'getHeroList' });
    if (res?.ecode === 0 && Array.isArray(res.heroes)) {
      heroList.value = res.heroes;
      return true;
    } else {
      ElMessage.error({ message: res?.direction || '拉取守卫失败', duration: 2000 });
      return false;
    }
  } catch (e) {
    ElMessage.error({ message: '拉取守卫异常：' + e, duration: 2000 });
    return false;
  } finally {
    loadingHero.value = false;
  }
}

async function importCurrentTeams(silent = false) {
  loadingImport.value = true;
  try {
    if (heroList.value.length === 0) {
      await loadHeroList();
    }
    if (yanlingList.value.length === 0) {
      await loadYanlingList();
    }

    const res = await shark.invoke('getShowData', { functionName: 'getCurrentTeams' });
    if (res?.ecode !== 0) {
      if (!silent) {
        ElMessage.error({
          message: res?.direction || `导入失败(ecode=${res?.ecode})`,
          duration: 3000
        });
      }
      return false;
    }

    const teams = res.teams || [[], [], []];
    for (let i = 0; i < TEAM_MAX; i++) {
      teamSelections.value[i + 1] = Array.isArray(teams[i]) ? teams[i].slice() : [];
    }
    writeTeamRule();

    activeCollapse.value = [];
    for (let i = 1; i <= TEAM_MAX; i++) {
      if ((teamSelections.value[i] || []).length > 0) {
        activeCollapse.value.push(String(i));
      }
    }

    if (!silent) {
      const total = teams.reduce((s, t) => s + (Array.isArray(t) ? t.length : 0), 0);
      ElMessage.success({
        message: `已导入当前上阵队伍（共 ${total} 个守卫）`,
        duration: 2000
      });
    }
    return true;
  } catch (e) {
    if (!silent) ElMessage.error({ message: '导入异常：' + e, duration: 2000 });
    return false;
  } finally {
    loadingImport.value = false;
  }
}

function isSelectedElsewhere(idx, currentTeam) {
  for (let t = 1; t <= TEAM_MAX; t++) {
    if (t === currentTeam) continue;
    if ((teamSelections.value[t] || []).includes(idx)) return true;
  }
  return false;
}

const optionsPerTeam = computed(() => {
  const out = { 1: [], 2: [], 3: [] };
  for (let t = 1; t <= TEAM_MAX; t++) {
    const own = teamSelections.value[t] || [];
    out[t] = heroList.value.filter(h => {
      if (own.includes(h.heroIndex)) return true;
      if (isSelectedElsewhere(h.heroIndex, t)) return false;
      return true;
    });
  }
  return out;
});

function heroLabel(h) {
  let name = h.heroName;
  if (!name || name === '未知') {
    name = h.heroId != null ? `守卫id=${h.heroId}` : '未命名守卫';
  }
  const nick = h.nickName ? ` 「${h.nickName}」` : '';
  const zz = h.zzshow ? ' [坐镇]' : '';
  return `${name}${nick} idx${h.heroIndex} lv${h.heroLevel} 战力${h.power}${zz}`;
}

const selectedCount = computed(() => ({
  1: (teamSelections.value[1] || []).length,
  2: (teamSelections.value[2] || []).length,
  3: (teamSelections.value[3] || []).length
}));

function heroOf(index) {
  return heroList.value.find(h => h.heroIndex === index) || null;
}

const teamDetails = computed(() => {
  const out = { 1: [], 2: [], 3: [] };
  for (let t = 1; t <= TEAM_MAX; t++) {
    const arr = teamSelections.value[t] || [];
    out[t] = arr.map(idx => {
      const h = heroOf(idx);
      return h
        ? { ...h }
        : { heroIndex: idx, heroId: null, heroName: `未加载(idx=${idx})`, nickName: '', heroLevel: '-', power: '-', zzshow: false };
    });
  }
  return out;
});

function rowsOf(teamIdx) {
  const list = teamDetails.value[teamIdx] || [];
  const rows = [];
  const totalRows = Math.ceil(HERO_MAX / ROW_SIZE);
  for (let r = 0; r < totalRows; r++) {
    rows.push(list.slice(r * ROW_SIZE, r * ROW_SIZE + ROW_SIZE));
  }
  return rows;
}

function summaryOf(teamIdx) {
  const list = teamDetails.value[teamIdx] || [];
  const ylName = selectedYanlingName(teamIdx);
  const ylPart = ylName ? `🦄${ylName}｜` : '';
  if (list.length === 0) return ylPart || '（未选择）';
  const names = list.map(h => h.nickName || h.heroName).slice(0, 3);
  const suffix = list.length > 3 ? ` 等${list.length}个` : '';
  return ylPart + names.join('、') + suffix;
}

function removeFromTeam(teamIdx, heroIndex) {
  const arr = teamSelections.value[teamIdx] || [];
  const pos = arr.indexOf(heroIndex);
  if (pos >= 0) arr.splice(pos, 1);
}

function moveInTeam(teamIdx, heroIndex, dir) {
  const arr = teamSelections.value[teamIdx] || [];
  const pos = arr.indexOf(heroIndex);
  if (pos < 0) return;
  const target = pos + dir;
  if (target < 0 || target >= arr.length) return;
  const tmp = arr[pos];
  arr[pos] = arr[target];
  arr[target] = tmp;
}

function isFirstInTeam(teamIdx, heroIndex) {
  const arr = teamSelections.value[teamIdx] || [];
  return arr[0] === heroIndex;
}
function isLastInTeam(teamIdx, heroIndex) {
  const arr = teamSelections.value[teamIdx] || [];
  return arr[arr.length - 1] === heroIndex;
}

watch(teamSelections, () => writeTeamRule(), { deep: true });

onMounted(async () => {
  detectScreen();
  if (typeof window !== 'undefined') {
    window.addEventListener('resize', detectScreen);
  }

  // ★ 兜底：team_up 若为非法值（历史脏数据），重置为 0（无）
  if (![0, 1, 2, 5].includes(Number(shark.rule.team_up))) {
    shark.rule.team_up = 0;
  }

  if (shark.rule.team_up === 5) {
    await loadHeroList();
    await loadYanlingList();
  }

  let hasLocal = false;
  for (let i = 1; i <= TEAM_MAX; i++) {
    const parsed = parseTeamRule(shark.rule['team' + i]);
    teamSelections.value[i] = parsed;
    if (parsed.length > 0) hasLocal = true;
  }

  if (!hasLocal) {
    await importCurrentTeams(true);
  }
});

watch(
  () => shark.rule.team_up,
  (val) => {
    const v = Number(val);
    if (v === 5) {
      if (heroList.value.length === 0 && !loadingHero.value) loadHeroList();
      if (yanlingList.value.length === 0 && !loadingYanling.value) loadYanlingList();
    }
  }
);
</script>

<template>
  <el-card class="main-card">
    <template #header>
      <div class="card-header">
        <span>⚙️ 牧野争霸设置</span>
      </div>
    </template>

    <el-form
      :label-width="isMobile ? 'auto' : '200px'"
      :label-position="isMobile ? 'top' : 'right'"
    >
      <el-form-item label="领取分享助威礼">
        <el-switch v-model="shark.rule.share_gift" :active-value="1" :inactive-value="0" />
      </el-form-item>

      <el-form-item label="自动报名（12点）">
        <el-switch v-model="shark.rule.team_join" :active-value="1" :inactive-value="0" />
      </el-form-item>

      <el-form-item label="自动领奖励（8点）">
        <el-switch v-model="shark.rule.jifen_gift" :active-value="1" :inactive-value="0" />
      </el-form-item>

      <el-form-item label="自动领取成就奖励">
        <el-switch v-model="shark.rule.chengjiu_gift" :active-value="1" :inactive-value="0" />
      </el-form-item>

      <el-form-item label="参赛组队方式">
        <el-select v-model="shark.rule.team_up" style="width: 100%; max-width: 300px;">
          <el-option label="无" :value="0" />
          <el-option label="按守卫战力高低自动组队" :value="1" />
          <el-option label="手动配置守卫组队" :value="5" />
          <el-option label="队伍全下阵（清空所有队伍）" :value="2" />
        </el-select>
      </el-form-item>

      <!-- ============ 队伍全下阵 ============ -->
      <el-alert
        v-if="Number(shark.rule.team_up) === 2"
        type="warning"
        :closable="false"
        show-icon
        style="margin-bottom: 12px;"
        title="已开启【队伍全下阵】"
        description="主循环每次执行时会检查服务器上是否还有队伍，只要存在守卫就会被全部下阵（同时下阵所有队伍已上阵的言灵）。切回其他组队方式后会停止。"
      />

      <!-- ============ 自动组队：言灵自动分配说明 ============ -->
      <el-alert
        v-if="Number(shark.rule.team_up) === 1"
        type="info"
        :closable="false"
        show-icon
        style="margin-bottom: 12px;"
        title="言灵将按（星级 → 等级）自动分配"
        description="按守卫战力自动组队时，言灵也会按（星级 → 等级）降序依次分配给队伍1/2/3。如需手动指定每队言灵，请切换为「手动配置守卫组队」。"
      />

      <!-- ============ 手动组队 ============ -->
      <template v-if="shark.rule.team_up === 5">
        <el-divider content-position="left">
          🛡️ 参赛队伍配置（每队最多 {{ HERO_MAX }} 人，每排 {{ ROW_SIZE }} 人）
        </el-divider>

        <div class="op-row">
          <el-button @click="loadHeroList" :loading="loadingHero" size="small">
            🔄 拉取守卫列表
          </el-button>
          <el-button @click="loadYanlingList" :loading="loadingYanling" size="small">
            🦄 拉取言灵列表
          </el-button>
          <el-button @click="importCurrentTeams(false)" :loading="loadingImport" size="small" type="primary">
            ⬇️ 导入当前队伍
          </el-button>
        </div>
        <div class="op-tip">
          共 {{ heroList.length }} 个守卫、{{ yanlingList.length }} 只言灵；
          已被其他队伍选中的守卫/言灵会从下拉中隐藏
        </div>

        <el-alert
          v-if="!hasAnySelected"
          type="warning"
          :closable="false"
          show-icon
          style="margin-bottom: 12px;"
          title="本地未配置任何守卫"
          description="此时后台会跳过后台队伍同步，不会下阵服务器已有队伍。请点「导入当前队伍」或从下拉里选择守卫后再保存。"
        />

        <!-- 每队：言灵 + 下拉 + 折叠明细 -->
        <div v-for="i in TEAM_MAX" :key="i" class="team-block">
          <div class="team-header">
            <span>队伍{{ i }}</span>
            <span v-if="selectedYanlingName(i)" class="team-yanling-badge">
              🦄 {{ selectedYanlingName(i) }}
            </span>
            <span class="team-count">{{ selectedCount[i] }} / {{ HERO_MAX }}</span>
          </div>

          <!-- ★ 每队言灵下拉 -->
          <div class="yanling-row">
            <span class="yanling-label">🦄 言灵</span>
            <el-select
              v-model="shark.rule['yanling' + i]"
              clearable
              placeholder="不选则本队不上阵言灵"
              style="flex: 1;"
              :loading="loadingYanling"
            >
              <el-option
                v-for="y in optionsPerTeamYanling[i]"
                :key="y.yanlingId"
                :label="yanlingLabel(y)"
                :value="y.yanlingId"
              />
            </el-select>
          </div>

          <el-select
            v-model="teamSelections[i]"
            multiple
            collapse-tags
            collapse-tags-tooltip
            :multiple-limit="HERO_MAX"
            placeholder="点击选择守卫"
            style="width: 100%;"
            :loading="loadingHero"
          >
            <el-option
              v-for="h in optionsPerTeam[i]"
              :key="h.heroIndex"
              :label="heroLabel(h)"
              :value="h.heroIndex"
              :disabled="h.zzshow"
            />
          </el-select>

          <el-collapse v-model="activeCollapse" style="margin-top: 8px;">
            <el-collapse-item :name="String(i)">
              <template #title>
                <div class="collapse-title">
                  <el-tag type="primary" size="small">已选明细</el-tag>
                  <span class="collapse-count">{{ selectedCount[i] }} / {{ HERO_MAX }} 人</span>
                  <span class="collapse-summary">{{ summaryOf(i) }}</span>
                </div>
              </template>

              <div v-if="teamDetails[i].length === 0" class="empty-tip">
                该队伍尚未选择守卫
              </div>

              <template v-else>
                <div v-for="(row, ri) in rowsOf(i)" :key="ri" style="margin-bottom: 10px;">
                  <div class="row-header">
                    <el-tag size="small" type="warning" effect="plain">第 {{ ri + 1 }} 排</el-tag>
                    <span class="row-hint">
                      {{ row.length }} / {{ ROW_SIZE }} 人
                      <template v-if="ri === 0">（前排）</template>
                      <template v-else-if="ri === rowsOf(i).length - 1 && rowsOf(i).length > 1">（后排）</template>
                      <template v-else>（中排）</template>
                    </span>
                  </div>

                  <el-table
                    v-if="row.length > 0"
                    :data="row"
                    size="small"
                    border
                    style="width: 100%;"
                  >
                    <el-table-column label="序" width="70" align="center">
                      <template #default="{ row: r }">
                        <el-button
                          size="small"
                          text
                          :disabled="isFirstInTeam(i, r.heroIndex)"
                          @click="moveInTeam(i, r.heroIndex, -1)"
                        >↑</el-button>
                        <el-button
                          size="small"
                          text
                          :disabled="isLastInTeam(i, r.heroIndex)"
                          @click="moveInTeam(i, r.heroIndex, 1)"
                        >↓</el-button>
                      </template>
                    </el-table-column>

                    <el-table-column type="index" label="#" width="42" align="center" />
                    <el-table-column label="英雄" min-width="120">
                      <template #default="{ row: r }">
                        <span style="font-weight: 600;">{{ r.heroName }}</span>
                        <span v-if="r.nickName" style="color: #909399;"> 「{{ r.nickName }}」</span>
                      </template>
                    </el-table-column>
                    <el-table-column prop="heroIndex" label="idx" width="55" align="center" />
                    <el-table-column prop="heroLevel" label="等级" width="55" align="center" />
                    <el-table-column prop="power" label="战力" width="80" align="center" sortable />
                    <el-table-column label="操作" width="70" align="center">
                      <template #default="{ row: r }">
                        <el-button
                          size="small"
                          type="danger"
                          text
                          @click="removeFromTeam(i, r.heroIndex)"
                        >移除</el-button>
                      </template>
                    </el-table-column>
                  </el-table>

                  <div v-else class="empty-row">空</div>
                </div>
              </template>
            </el-collapse-item>
          </el-collapse>
        </div>

        <el-alert
          type="info"
          :closable="false"
          style="margin-bottom: 12px;"
          title="提示：带 [坐镇] 标记的守卫会自动禁用；已被其他队伍选中的守卫/言灵会从下拉里隐藏。"
        />
      </template>

      <el-divider content-position="left">🛒 商店兑换</el-divider>

      <el-form-item
        v-for="shop in shops"
        :key="shop.ruleKey"
        :label="shop.name + '兑换'"
      >
        <el-select
          v-model="shark.rule[shop.ruleKey]"
          multiple
          collapse-tags
          style="width: 100%;"
          placeholder="选择要兑换的道具（可多选）"
        >
          <el-option
            v-for="g in shop.goods"
            :key="g.value"
            :label="g.name"
            :value="g.value"
          />
        </el-select>
      </el-form-item>
    </el-form>
  </el-card>
</template>

<style>
.el-form-item {
  margin-bottom: 12px;
}

.op-row {
  display: flex;
  flex-wrap: wrap;
  gap: 8px;
  margin-bottom: 6px;
}
.op-tip {
  color: #909399;
  font-size: 12px;
  margin-bottom: 12px;
  line-height: 1.5;
}

.team-block {
  margin-bottom: 14px;
  padding: 10px 12px;
  border: 1px solid #ebeef5;
  border-radius: 6px;
  background: #fafafa;
}
.team-header {
  display: flex;
  align-items: center;
  gap: 8px;
  font-weight: 600;
  color: #303133;
  margin-bottom: 6px;
  font-size: 14px;
}
.team-yanling-badge {
  font-weight: normal;
  font-size: 12px;
  color: #7c3aed;
  background: #f3e8ff;
  border: 1px solid #e9d5ff;
  border-radius: 10px;
  padding: 1px 8px;
}
.team-count {
  margin-left: auto;
  color: #909399;
  font-weight: normal;
  font-size: 12px;
}

.yanling-row {
  display: flex;
  align-items: center;
  gap: 8px;
  margin-bottom: 8px;
}
.yanling-label {
  color: #606266;
  font-size: 13px;
  flex-shrink: 0;
}

.collapse-title {
  display: flex;
  align-items: center;
  gap: 8px;
  width: 100%;
  padding-right: 8px;
  overflow: hidden;
}
.collapse-count {
  color: #606266;
  font-size: 13px;
  white-space: nowrap;
}
.collapse-summary {
  color: #909399;
  font-size: 12px;
  overflow: hidden;
  text-overflow: ellipsis;
  white-space: nowrap;
  flex: 1;
}

.row-header {
  display: flex;
  align-items: center;
  gap: 8px;
  margin-bottom: 4px;
}
.row-hint {
  color: #909399;
  font-size: 12px;
}

.empty-tip {
  color: #909399;
  padding: 8px 0;
  font-size: 13px;
}
.empty-row {
  color: #c0c4cc;
  padding: 8px;
  border: 1px dashed #dcdfe6;
  border-radius: 4px;
  font-size: 13px;
  text-align: center;
}
</style>