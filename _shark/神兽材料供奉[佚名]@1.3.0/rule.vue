<script setup>
import { inject } from 'vue'

const shark = inject('shark')

const tip = '顺序:魂-牙-羽-血, 用-分隔, 每项0-999; 0或留空=默认10次(每次消耗10个材料)'
</script>

<template>
  <el-form>
    <div>
      <el-text>供奉次数(-1无限|0不供奉|1-999总共供奉多少次)</el-text>
      <br />
      <el-input v-model="shark.rule.donateLimit" placeholder="-1=不限次数,0=不供奉" style="width: 240px" />
    </div>

    <div>
      <el-text>总保留材料数(全部神兽合计, 材料只取十位)</el-text>
      <br />
      <el-input v-model="shark.rule.keepTotal" placeholder="例:40, 留空=不保留" style="width: 240px" />
    </div>

    <div>
      <el-text>供奉启动门槛(总材料-总保留达到多少才开始, 默认100)</el-text>
      <br />
      <el-input v-model="shark.rule.startThreshold" placeholder="默认100" style="width: 240px" />
    </div>

    <div>
      <el-text>供奉获得真灵后停止</el-text>
      <br />
      <el-select v-model="shark.rule.zhenlingStop" placeholder="0=否" style="width: 240px">
        <el-option label="否" value="0" />
        <el-option label="是" value="1" />
      </el-select>
    </div>

    <div>
      <el-text>朱雀供奉次数(魂-牙-羽-血)</el-text>
      <br />
      <el-input v-model="shark.rule.zhuqueCounts" placeholder="例:10-0-5-20, 0=默认10次" style="width: 240px" />
    </div>

    <div>
      <el-text>青龙供奉次数(魂-牙-羽-血)</el-text>
      <br />
      <el-input v-model="shark.rule.qinglongCounts" placeholder="例:10-0-5-20, 0=默认10次" style="width: 240px" />
    </div>

    <div>
      <el-text>白虎供奉次数(魂-牙-羽-血)</el-text>
      <br />
      <el-input v-model="shark.rule.baihuCounts" placeholder="例:10-0-5-20, 0=默认10次" style="width: 240px" />
    </div>

    <div>
      <el-text>玄武供奉次数(魂-牙-羽-血)</el-text>
      <br />
      <el-input v-model="shark.rule.xuanwuCounts" placeholder="例:10-0-5-20, 0=默认10次" style="width: 240px" />
    </div>

    <div>
      <el-text>朱雀保留材料(魂-牙-羽-血)</el-text>
      <br />
      <el-input v-model="shark.rule.zhuqueKeep" placeholder="例:5-0-3-10, 留空=不保留" style="width: 240px" />
    </div>

    <div>
      <el-text>青龙保留材料(魂-牙-羽-血)</el-text>
      <br />
      <el-input v-model="shark.rule.qinglongKeep" placeholder="例:5-0-3-10, 留空=不保留" style="width: 240px" />
    </div>

    <div>
      <el-text>白虎保留材料(魂-牙-羽-血)</el-text>
      <br />
      <el-input v-model="shark.rule.baihuKeep" placeholder="例:5-0-3-10, 留空=不保留" style="width: 240px" />
    </div>

    <div>
      <el-text>玄武保留材料(魂-牙-羽-血)</el-text>
      <br />
      <el-input v-model="shark.rule.xuanwuKeep" placeholder="例:5-0-3-10, 留空=不保留" style="width: 240px" />
    </div>

    <div>
      <el-text>两次运行间隔(小时)</el-text>
      <br />
      <el-input v-model="shark.rule.roundGap" placeholder="默认12小时" style="width: 240px" />
    </div>
  </el-form>
</template>

<style scoped></style>