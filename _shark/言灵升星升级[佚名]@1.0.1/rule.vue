<script setup>
import { inject } from 'vue'
const shark = inject('shark')
</script>

<template>
  <el-form>
    <div>
      <el-text>① 全部言灵培养模式(必选)</el-text>
      <br />
      <el-select v-model="shark.rule.allMode" placeholder="请选择" style="width: 380px">
        <el-option label="不升星和等级(默认)" value="0" />
        <el-option label="升级全部言灵星和等级" value="1" />
        <el-option label="只升星" value="2" />
        <el-option label="只升级" value="3" />
      </el-select>
      <br />
      <el-text size="small" type="info">
        对所有言灵生效。选1/2/3时必须填写②统一目标值, 否则全局培养不生效。
      </el-text>
    </div>

    <div style="margin-top: 16px">
      <el-text>② 全部言灵统一目标值(能升就升模式下可留空)</el-text>
      <br />
      <el-input
        v-model="shark.rule.allTarget"
        placeholder="留空=能升就升(直冲满级)"
        style="width: 380px"
      />
      <br />
      <el-text size="small" type="info">
        能升就升: 材料够就一直升, 直到满级(资质50/星级16)或材料不足自动停。
      </el-text>
    </div>

    <div style="margin-top: 16px">
      <el-text>③ 全局忽略言灵id(逗号分隔)</el-text>
      <br />
      <el-input
        v-model="shark.rule.ignoreYanling"
        placeholder="例: 102,105 (这些言灵完全不培养)"
        style="width: 380px"
      />
      <br />
      <el-text size="small" type="info">
        ★最高优先级: 忽略列表中的言灵, 无论全局还是指定规则都不培养。
      </el-text>
    </div>

    <div style="margin-top: 16px">
      <el-text>④ 指定言灵规则(优先于全局, 留空=不启用)</el-text>
      <br />
      <el-input
        v-model="shark.rule.yanlingRules"
        type="textarea"
        :rows="3"
        placeholder="例: 101=48,101s=8,103=30,104s=5"
        style="width: 380px"
      />
      <br />
      <el-text size="small" type="info">
        格式: 言灵id=等级(资质) | 言灵id s=星级(蕴灵), 多个逗号分隔。
        指定id以这里为准, 与全局叠加取最高目标; 未指定的言灵走①②。被③忽略的言灵除外。
      </el-text>
    </div>

    <div style="margin-top: 16px">
      <el-text>⑤ 两轮间隔(小时, 默认12, 最大24)</el-text>
      <br />
      <el-input v-model="shark.rule.roundGap" placeholder="默认12, 最大24" style="width: 360px" />
    </div>

    <div style="margin-top: 16px">
      <el-text size="small" type="info">
        消耗 — 升星(碎片11200+id): 0~2星20 | 3~6星40 | 7→8星80突破 | 8~10星60 | 11→12星120突破 | 12~14星100 | 15→16星200突破, 最高16星。
        资质(资质丹11001): 1级起50/级递增, 最高50级。
        面板手动升级不受忽略列表限制。
      </el-text>
    </div>
  </el-form>
</template>

<style scoped></style>