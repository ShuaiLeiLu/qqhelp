<script setup>
import {inject} from 'vue'

const shark = inject('shark')

// 本期节气作物果实锁定、解锁操作 选项
const isLock2Options = [
  {
    value: 0,
    label: '不操作',
  },
  {
    value: 1,
    label: '锁定',
  },
  {
    value: 2,
    label: '解锁',
  }
]
// 往期节气作物果实解锁操作 选项
const isLock3Options = [
  {
    value: 0,
    label: '不操作',
  },
  {
    value: 2,
    label: '解锁',
  }
]
// 舌尖上的美食活动作物果实锁定、解锁操作 选项
const isLock1Options = [
  {
    value: 0,
    label: '不操作',
  },
  {
    value: 1,
    label: '锁定',
  },
  {
    value: 2,
    label: '解锁',
  }
]
// 农场运输机订单作物果实锁定、解锁操作 选项
const isLock4Options = [
  {
    value: 0,
    label: '不操作',
  },
  {
    value: 1,
    label: '锁定',
  },
  {
    value: 2,
    label: '解锁',
  }
]
// 农场小摊作物果实锁定、解锁操作
const isLock5Options = [
  {
    value: 0,
    label: '不操作',
  },
  {
    value: 1,
    label: '锁定',
  },
  {
    value: 2,
    label: '解锁',
  }
]
// 农场加工坊作物果实锁定、解锁操作
const isLock6Options = [
  {
    value: 0,
    label: '不操作',
  },
  {
    value: 1,
    label: '锁定',
  },
  {
    value: 2,
    label: '解锁',
  }
]
// 农场订单小屋作物果实和成鱼锁定、解锁操作
const isLock8Options = [
  {
    value: 0,
    label: '不操作',
  },
  {
    value: 1,
    label: '锁定',
  },
  {
    value: 2,
    label: '解锁',
  }
]
// 农场牧草锁定、解锁操作
const isLock9Options = [
  {
    value: 0,
    label: '不操作',
  },
  {
    value: 1,
    label: '锁定',
  },
  {
    value: 2,
    label: '解锁',
  }
]
// 特殊情况以外的作物果实和成鱼解锁操作
const isLock7Options = [
  {
    value: 0,
    label: '不操作',
  },
  {
    value: 2,
    label: '解锁特殊情况以外的作物果实和成鱼',
  },
  {
    value: 3,
    label: '只解锁特殊情况以外的作物果实',
  },
  {
    value: 4,
    label: '只解锁特殊情况以外的成鱼',
  }
]

</script>

<template>
  <el-form>
    <!--  本期节气作物果实锁定、解锁操作  -->
    <div>
      <el-text>本期节气作物果实锁定、解锁操作</el-text>
      <br/>
      <el-select v-model="shark.rule.isLock2" placeholder="无" style="width: 240px">
        <el-option
            v-for="item in isLock2Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  往期节气作物果实解锁操作  -->
    <div>
      <el-text>往期节气作物果实解锁操作</el-text>
      <br/>
      <el-select v-model="shark.rule.isLock3" placeholder="无" style="width: 240px">
        <el-option
            v-for="item in isLock3Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  舌尖上的美食活动作物果实锁定、解锁操作  -->
    <div>
      <el-text>舌尖上的美食活动作物果实锁定、解锁操作</el-text>
      <br/>
      <el-select v-model="shark.rule.isLock1" placeholder="无" style="width: 240px">
        <el-option
            v-for="item in isLock1Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  农场运输机订单作物果实锁定、解锁操作  -->
    <div>
      <el-text>农场运输机订单作物果实锁定、解锁操作</el-text>
      <br/>
      <el-select v-model="shark.rule.isLock4" placeholder="无" style="width: 240px">
        <el-option
            v-for="item in isLock4Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  农场小摊作物果实锁定、解锁操作  -->
    <div>
      <el-text>农场小摊作物果实锁定、解锁操作</el-text>
      <br/>
      <el-select v-model="shark.rule.isLock5" placeholder="无" style="width: 240px">
        <el-option
            v-for="item in isLock5Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  农场加工坊作物果实锁定、解锁操作  -->
    <div>
      <el-text>农场加工坊作物果实锁定、解锁操作</el-text>
      <br/>
      <el-select v-model="shark.rule.isLock6" placeholder="无" style="width: 240px">
        <el-option
            v-for="item in isLock6Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  农场订单小屋作物果实和成鱼锁定、解锁操作  -->
    <div>
      <el-text>农场订单小屋作物果实和成鱼锁定、解锁操作</el-text>
      <br/>
      <el-select v-model="shark.rule.isLock8" placeholder="无" style="width: 240px">
        <el-option
            v-for="item in isLock8Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  农场牧草锁定、解锁操作  -->
    <div>
      <el-text>农场牧草锁定、解锁操作</el-text>
      <br/>
      <el-select v-model="shark.rule.isLock9" placeholder="无" style="width: 240px">
        <el-option
            v-for="item in isLock9Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  特殊情况以外的作物果实和成鱼解锁操作  -->
    <div>
      <el-text>特殊情况以外的作物果实和成鱼解锁操作</el-text>
      <br/>
      <el-select v-model="shark.rule.isLock7" placeholder="无" style="width: 240px">
        <el-option
            v-for="item in isLock7Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
      <el-tooltip effect="dark" content="特殊情况是，节气，美食，运输机，小摊，加工坊，订单小屋（含成鱼），牧草" placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>
  </el-form>
</template>
<style scoped></style>
