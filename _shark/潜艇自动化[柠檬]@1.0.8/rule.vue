<!-- 由 3.0 pluginInputs 数据驱动生成; key 与 shark.rule 完全一致, 勿手改 key
     页签用 el-radio-group(宿主已验证可用), 禁用 el-tabs -->
<script setup>
import { inject, ref, computed } from "vue";
import { ElMessage } from "element-plus";

const shark = inject("shark");
const viewName = ref("设置");

/* 与 pluginInputs 一一对应 */
const inputs = [
  {
    "key": "mainSwitch",
    "title": "主开关",
    "type": "checkbox",
    "ph": "勾选后插件才会运行"
  },
  {
    "key": "runMode",
    "title": "运行模式",
    "type": "select",
    "ph": "默认手动设置",
    "options": [
      {
        "value": 1,
        "name": "自动模式（新手推荐）"
      },
      {
        "value": 2,
        "name": "手动设置"
      }
    ]
  },
  {
    "key": "oilSwitch",
    "title": "扳手开关",
    "type": "muti-select",
    "ph": "默认不使用扳手, 可多选!",
    "options": [
      {
        "value": 1,
        "name": "使用免费扳手"
      },
      {
        "value": 2,
        "name": "使用收费扳手"
      }
    ]
  },
  {
    "key": "keepPaidWrench",
    "title": "保留收费扳手数量",
    "type": "text",
    "ph": "数字, 不填默认为0; 收费扳手数量小于等于该值时就停止使用收费扳手!"
  },
  {
    "key": "oresLength",
    "title": "订单提交",
    "type": "select",
    "ph": "订单提交方式, 默认不提交订单!",
    "options": [
      {
        "value": 0,
        "name": "不提交订单"
      },
      {
        "value": 1,
        "name": "提交所有订单"
      },
      {
        "value": 2,
        "name": "手动设置"
      }
    ]
  },
  {
    "key": "orderMinCoin",
    "title": "订单金币至少",
    "type": "text",
    "ph": "数字, 不填默认为0; 只提交订单金币大于等于该值的订单!"
  },
  {
    "key": "orderMinExp",
    "title": "订单经验至少",
    "type": "text",
    "ph": "数字, 不填默认为0; 只提交订单经验大于等于该值的订单!"
  },
  {
    "key": "orderMinOre",
    "title": "订单矿石至少",
    "type": "text",
    "ph": "数字, 不填默认为1; 只提交订单矿石种类大于等于该值的订单!"
  },
  {
    "key": "autoUnlockShip",
    "title": "自动解锁潜艇",
    "type": "checkbox",
    "ph": "勾选后自动解锁新潜艇(需金币达到保留金币数量)"
  },
  {
    "key": "autoUnlockOrder",
    "title": "自动解锁订单",
    "type": "checkbox",
    "ph": "勾选后自动解锁新订单(需金币达到保留金币数量)"
  },
  {
    "key": "keepCoin",
    "title": "保留金币数量",
    "type": "text",
    "ph": "数字, 不填默认为10000; 解锁后金币大于等于该值才解锁!"
  },
  {
    "key": "autoResetShip",
    "title": "自动重置潜艇",
    "type": "checkbox",
    "ph": "勾选后自动重置潜艇技能"
  },
  {
    "key": "autoSkill",
    "title": "自动合成升级技能",
    "type": "checkbox",
    "ph": "勾选后自动合成/升级技能"
  },
  {
    "key": "autoInstallSkill",
    "title": "自动装卸技能",
    "type": "checkbox",
    "ph": "勾选后自动装卸技能"
  },
  {
    "key": "autoUnlockArea",
    "title": "自动解锁海域",
    "type": "select",
    "ph": "默认不自动解锁!",
    "options": [
      {
        "value": 0,
        "name": "不自动解锁"
      },
      {
        "value": 1,
        "name": "最低海域解锁"
      },
      {
        "value": 2,
        "name": "最高海域解锁"
      }
    ]
  },
  {
    "key": "goodsIdArr",
    "title": "购买商品",
    "type": "muti-select",
    "ph": "选择想购买商品!",
    "options": [
      {
        "value": 1571,
        "name": "初级零件"
      },
      {
        "value": 1572,
        "name": "中级零件"
      },
      {
        "value": 1573,
        "name": "高级零件"
      },
      {
        "value": 1574,
        "name": "超级零件"
      },
      {
        "value": 1551,
        "name": "抵御碎片"
      },
      {
        "value": 1552,
        "name": "加速碎片"
      },
      {
        "value": 1553,
        "name": "探索碎片"
      },
      {
        "value": 1554,
        "name": "节能碎片"
      },
      {
        "value": 1555,
        "name": "掠夺碎片"
      },
      {
        "value": 274,
        "name": "红色营养液"
      },
      {
        "value": 275,
        "name": "黄色营养液"
      },
      {
        "value": 276,
        "name": "白色营养液"
      },
      {
        "value": 1575,
        "name": "深海红晶石"
      },
      {
        "value": 1576,
        "name": "深海蓝晶石"
      },
      {
        "value": 1577,
        "name": "深海绿晶石"
      },
      {
        "value": 1578,
        "name": "深海黄晶石"
      },
      {
        "value": 2173,
        "name": "三色精华"
      },
      {
        "value": 2174,
        "name": "七彩精华"
      },
      {
        "value": 2471,
        "name": "改装晶块"
      },
      {
        "value": 4276,
        "name": "叉枝藻"
      },
      {
        "value": 4272,
        "name": "粗枝软骨藻"
      },
      {
        "value": 4271,
        "name": "鹅掌菜"
      },
      {
        "value": 4278,
        "name": "海人草"
      },
      {
        "value": 4275,
        "name": "海蛇草"
      },
      {
        "value": 4277,
        "name": "拟厚膜藻"
      },
      {
        "value": 4274,
        "name": "石莼"
      },
      {
        "value": 4273,
        "name": "小石花菜"
      }
    ]
  },
  {
    "key": "autoSelectShip",
    "title": "自动选择潜艇",
    "type": "checkbox",
    "ph": "勾选后自动派出深度大于等于最低深度要求(含技能加的深度)的潜艇, 指定派出潜艇设置无效!"
  },
  {
    "key": "minShipDepth",
    "title": "最低深度要求",
    "type": "text",
    "ph": "数字, 不填默认为0; 自动派出深度大于等于该值的潜艇(含技能)!"
  },
  {
    "key": "shipIdArr",
    "title": "指定派出潜艇",
    "type": "muti-select",
    "ph": "未勾选自动选择潜艇时, 指定派出的潜艇!",
    "options": [
      {
        "value": 1,
        "name": "初心者号"
      },
      {
        "value": 2,
        "name": "探险家号"
      },
      {
        "value": 3,
        "name": "勇气号"
      },
      {
        "value": 4,
        "name": "阳光号"
      },
      {
        "value": 5,
        "name": "挑战者号"
      },
      {
        "value": 6,
        "name": "梦想号"
      },
      {
        "value": 7,
        "name": "寻宝者号"
      },
      {
        "value": 8,
        "name": "追光者号"
      },
      {
        "value": 9,
        "name": "海恋号"
      },
      {
        "value": 10,
        "name": "终结者号"
      },
      {
        "value": 11,
        "name": "外星人号"
      },
      {
        "value": 12,
        "name": "大鲨鱼号"
      },
      {
        "value": 13,
        "name": "魔法球号"
      },
      {
        "value": 14,
        "name": "三栖豪车"
      },
      {
        "value": 15,
        "name": "土豪金号"
      }
    ]
  },
  {
    "key": "autoSelectArea",
    "title": "自动选择海域",
    "type": "select",
    "ph": "默认不自动选择海域; 开启后指定探险海域设置无效!",
    "options": [
      {
        "value": 0,
        "name": "不自动选择海域"
      },
      {
        "value": 1,
        "name": "能派遣的最高海域"
      },
      {
        "value": 2,
        "name": "能挖全矿石的最高海域"
      },
      {
        "value": 3,
        "name": "所需矿石的海域"
      }
    ]
  },
  {
    "key": "areaIdArr",
    "title": "指定探险海域",
    "type": "muti-select",
    "ph": "未开启自动选择海域时, 指定探险的海域!",
    "options": [
      {
        "value": 1,
        "name": "1号海域(最大深度9)"
      },
      {
        "value": 2,
        "name": "2号海域(最大深度14)"
      },
      {
        "value": 3,
        "name": "3号海域(最大深度20)"
      },
      {
        "value": 4,
        "name": "4号海域(最大深度28)"
      },
      {
        "value": 5,
        "name": "5号海域(最大深度38)"
      },
      {
        "value": 6,
        "name": "6号海域(最大深度50)"
      },
      {
        "value": 7,
        "name": "7号海域(最大深度64)"
      },
      {
        "value": 8,
        "name": "8号海域(最大深度80)"
      },
      {
        "value": 9,
        "name": "9号海域(最大深度98)"
      },
      {
        "value": 10,
        "name": "10号海域(最大深度118)"
      }
    ]
  },
  {
    "key": "upgradeShipId",
    "title": "选择升级潜艇",
    "type": "select",
    "ph": "选择升级潜艇, 不选择不升级!",
    "options": [
      {
        "value": 0,
        "name": "不选择潜艇"
      },
      {
        "value": -1,
        "name": "自动升级潜艇"
      },
      {
        "value": 1,
        "name": "初心者号"
      },
      {
        "value": 2,
        "name": "探险家号"
      },
      {
        "value": 3,
        "name": "勇气号"
      },
      {
        "value": 4,
        "name": "阳光号"
      },
      {
        "value": 5,
        "name": "挑战者号"
      },
      {
        "value": 6,
        "name": "梦想号"
      },
      {
        "value": 7,
        "name": "寻宝者号"
      },
      {
        "value": 8,
        "name": "追光者号"
      },
      {
        "value": 9,
        "name": "海恋号"
      },
      {
        "value": 10,
        "name": "终结者号"
      },
      {
        "value": 11,
        "name": "外星人号"
      },
      {
        "value": 12,
        "name": "大鲨鱼号"
      },
      {
        "value": 13,
        "name": "魔法球号"
      },
      {
        "value": 14,
        "name": "三栖豪车"
      },
      {
        "value": 15,
        "name": "土豪金号"
      }
    ]
  },
  {
    "key": "depth",
    "title": "潜艇探险深度",
    "type": "text",
    "ph": "数字, 提升上面选择升级潜艇的深度到填入值! 选择自动升级潜艇时无效!"
  }
];

/* 说明: 各设置项解释 */
const docs = [
  { t: "运行模式", d: "推荐使用自动模式，选择自动模式后除了商店以外，其他设置均无效。并会派遣所有潜艇本身潜水深度大于等于7的潜艇（不包含探索技能加的深度）" },
  { t: "自动解锁潜艇", d: "开启该功能，等级达到条件并且解锁后金币剩余大于等于保留金币数才自动解锁。自动模式默认开启" },
  { t: "自动解锁订单", d: "开启该功能，等级达到条件并且解锁后金币剩余大于等于保留金币数才自动解锁。自动模式默认开启" },
  { t: "自动重置潜艇", d: "开启该功能后，当潜艇潜力点加错点后，并且仓库有改装晶块，自动重置潜力点，并自动全加到潜水深度上。自动模式默认开启" },
  { t: "自动合成升级技能", d: "开启该功能后，当没有某个技能时并且该技能碎片已达100个及以上时自动合成该技能，碎片够升级技能时自动升级等级最高的技能。自动模式默认开启" },
  { t: "自动装卸技能", d: "开启该功能后，自动装上探索、节能、加速技能，并且选等级最高的装，如果装了抵御和掠夺技能或者低级探索、节能、加速技能时自动卸下该技能。自动模式默认开启" },
  { t: "自动解锁海域", d: "开启该功能后，潜艇最高深度达到该海域最低深度要求并且有10个对应的海域碎片时，自动解锁该海域。自动模式默认开启" },
  { t: "购买商品", d: "开启自动模式后，默认购买超级零件、高级零件、中级零件、初级零件、探索技能、节能技能、加速技能。手动选择的其他商品优先度朝后" },
  { t: "自动选择潜艇", d: "勾选后，自动派出深度大于等于最低深度要求（包含技能加的深度）的潜艇，此时指定派出潜艇设置无效；没有符合条件的潜艇时派出1号潜艇。自动模式默认开启（自动模式按本身深度不含技能大于等于7派遣）" },
  { t: "自动选择海域", d: "能派遣的最高海域：每艘潜艇派往它满足深度和燃油条件的编号最大的海域；能挖全矿石的最高海域：潜艇深度（包含技能加的深度）大于等于该海域最大深度才派遣，不足条件就降一个海域尝试；所需矿石的海域：派往能派遣的仓库矿石最少的海域。开启任意一种后指定探险海域设置无效，不选默认为不自动选择海域。自动模式默认能派遣的最高海域" },
  { t: "自动升级潜艇", d: "选择此选项后，解锁6号潜艇之前升级1-5号潜艇深度最高的一艘，直到解锁6号潜艇；解锁6号潜艇后自动升级6号及以后深度最深的一艘潜艇，直到深度达到118（算技能加的深度）。手动设置选择自动升级潜艇时也是同样的规则" }
];

/* 更新日志: 新版本在后, 默认选中最后一条 */
const versionLogs = ref([
  {
    version: "1.0.0",
    date: "2026-09-19",
    logs: [
      "增加全自动模式",
      "自动解锁潜艇功能",
      "自动解锁订单功能",
      "自动解锁海域功能",
      "自动重置潜艇功能",
      "自动合成升级技能功能",
      "自动装卸技能功能"
    ]
  },
  {
    version: "1.0.1",
    date: "2026-09-19",
    logs: [
      "修复规则设置页面无法显示设置项的问题"
    ]
  },
  {
    version: "1.0.2",
    date: "2026-09-19",
    logs: [
      "修复规则设置页面组件无法显示的问题"
    ]
  },
  {
    version: "1.0.3",
    date: "2026-09-19",
    logs: [
      "修复自动模式下会派出所有潜艇的问题"
    ]
  },
  {
    version: "1.0.4",
    date: "2026-09-19",
    logs: [
      "自动模式派遣条件修改为潜艇最大深度大于等于海域最低深度即可派出"
    ]
  },
  {
    version: "1.0.5",
    date: "2026-09-19",
    logs: [
      "自动装卸技能增加条件: 潜艇需处于空闲状态才进行安装和卸下技能操作"
    ]
  },
  {
    version: "1.0.6",
    date: "2026-09-19",
    logs: [
      "修复自动合成技能错误",
      "优化日志显示",
      "优化自动装卸技能逻辑"
    ]
  },
  {
    version: "1.0.7",
    date: "2026-09-20",
    logs: [
      "优化了两个小问题",
      "优化规则设置",
      "优化面板显示"

    ]
  },
  {
    version: "1.0.8",
    date: "2026-09-20",
    logs: [
      "整体结构做了重构",
      "优化了一些代码，占用内存更小",
      "修改了一些隐性BUG"

    ]
  }

]);
const selectedVersion = ref(versionLogs.value[versionLogs.value.length - 1].version);
const currentVersionLog = computed(() => {
  return versionLogs.value.find((log) => log.version === selectedVersion.value) || versionLogs.value[0];
});
</script>
<template>
  <el-form class="sub-auto-rule" label-position="left">
    <el-row>
      <el-col :span="24" style="display: flex; justify-content: center; align-items: flex-end">
        <span style="font-size: 20px; font-weight: bold">潜艇自动化</span>
      </el-col>
      <el-col :span="24" style="display: flex; justify-content: center; margin: 6px 0 10px">
        <el-text type="warning" size="small">推荐使用"运行模式-自动模式（新手推荐）"; 手动设置模式各项功能独立可配</el-text>
      </el-col>
    </el-row>

    <el-radio-group v-model="viewName" style="margin-left: 40px">
      <el-radio-button label="设置"/>
      <el-radio-button label="说明"/>
      <el-radio-button label="更新日志"/>
    </el-radio-group>

    <!-- 规则项 -->
    <div v-if="viewName == '设置'">
      <template v-for="inp in inputs" :key="inp.key">
        <!-- 文本输入 -->
        <el-form-item v-if="inp.type === 'text'" :label="inp.title + ':'">
          <el-tooltip :disabled="!inp.ph" :content="inp.ph" placement="top">
            <el-input
              v-model="shark.rule[inp.key]"
              :placeholder="inp.ph"
            />
          </el-tooltip>
        </el-form-item>

        <!-- 勾选框(勾=是/开启, 框在文字后面) -->
        <el-form-item v-else-if="inp.type === 'checkbox'" :label="inp.title + ':'">
          <el-tooltip :disabled="!inp.ph" :content="inp.ph" placement="top">
            <el-checkbox v-model="shark.rule[inp.key]" :true-value="1" :false-value="0" />
          </el-tooltip>
        </el-form-item>

        <!-- 单选下拉 -->
        <el-form-item v-else-if="inp.type === 'select'" :label="inp.title + ':'">
          <el-tooltip :disabled="!inp.ph" :content="inp.ph" placement="top">
            <el-select
              v-model="shark.rule[inp.key]"
              :placeholder="inp.ph"
            >
              <el-option v-for="o in inp.options" :key="o.value" :label="o.name" :value="o.value" />
            </el-select>
          </el-tooltip>
        </el-form-item>

        <!-- 多选下拉 -->
        <el-form-item v-else :label="inp.title + ':'">
          <el-tooltip :disabled="!inp.ph" :content="inp.ph" placement="top">
            <el-select
              v-model="shark.rule[inp.key]"
              :placeholder="inp.ph"
              multiple
              clearable
              filterable
            >
              <el-option v-for="o in inp.options" :key="o.value" :label="o.name" :value="o.value" />
            </el-select>
          </el-tooltip>
        </el-form-item>
      </template>
    </div>

    <!-- 说明 -->
    <div v-if="viewName == '说明'">
      <el-divider content-position="left">
        <el-text>▶ 说明</el-text>
      </el-divider>
      <div style="padding: 0 20px;">
        <div v-for="(doc, index) in docs" :key="index" style="margin-bottom: 10px; line-height: 1.6; font-size: 13px;">
          <span style="font-weight: bold;">{{ doc.t }}：</span>{{ doc.d }}
        </div>
      </div>
    </div>

    <!-- 更新日志 -->
    <div v-if="viewName == '更新日志'">
      <el-divider content-position="left">
        <el-text>▶ 更新日志</el-text>
      </el-divider>
      <div style="padding: 20px;">
        <el-select
          v-model="selectedVersion"
          placeholder="请选择版本"
          style="width: 200px; margin-bottom: 20px;"
        >
          <el-option
            v-for="log in versionLogs"
            :key="log.version"
            :label="log.version + ' (' + log.date + ')'"
            :value="log.version"
          />
        </el-select>
        <div v-if="currentVersionLog" style="max-width: 800px; border: 1px solid #e4e7ed; border-radius: 4px; padding: 16px;">
          <div class="card-header">
            <span style="font-size: 16px; font-weight: bold;">
              {{ currentVersionLog.version }} - {{ currentVersionLog.date }}
            </span>
          </div>
          <ul style="padding-left: 20px;">
            <li
              v-for="(log, index) in currentVersionLog.logs"
              :key="index"
              style="margin-bottom: 8px; line-height: 1.5;"
            >
              {{ log }}
            </li>
          </ul>
        </div>
        <el-empty v-else description="暂无版本日志信息" style="max-width: 800px;" />
      </div>
    </div>
  </el-form>
</template>
<style>
.sub-auto-rule {
  font-size: 12px;
  color: #606266;
}
.sub-auto-rule .el-form-item {
  margin-bottom: 8px;
}
.sub-auto-rule .el-text:not(.el-text-tips) {
  font-weight: 800;
  font-size: 14px;
}
.sub-auto-rule .el-input,
.sub-auto-rule .el-select {
  width: 320px !important;
}
.sub-auto-rule .el-form-item__label {
  margin-left: 40px !important;
}
</style>
