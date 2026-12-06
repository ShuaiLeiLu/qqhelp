<script setup>
import {inject, onMounted, ref} from "vue";

const shark = inject("shark");

/*获取数据开始*/
const ydflrwexc = ref([
  {
    label: "SS随机精灵x1[1000]",
    value: 1,
    price: 1000
  },
  {
    label: "高级技能书x1[150]",
    value: 2,
    price: 150
  },
  {
    label: "小鱼苗x100[600]",
    value: 3,
    price: 600
  },
  {
    label: "萌宠时代x100[600]",
    value: 4,
    price: 600
  },
  {
    label: "高级训练糖果x50[300]",
    value: 5,
    price: 300
  }
]);

const jlqyConfig = ref({acttime: "", goods: [], libao: [], task: {index: [], list: {}}, reward: []});
const jlqy_qyexcs = ref([]);
const jlqy_hyexcs = ref([]);

onMounted(async () => {
  let MC_SpriteVenturesModule = await shark.invoke('@getJsonConfigElement', 'MCActivity', 'activity_list', {activity_module: 'MC_SpriteVenturesModule'});
  if (MC_SpriteVenturesModule) {
    if (MC_SpriteVenturesModule["time"]) {
      jlqyConfig.value["acttime"] = MC_SpriteVenturesModule["time"];
    }

    if (MC_SpriteVenturesModule["config"] && MC_SpriteVenturesModule["config"]["rewardNum"] && MC_SpriteVenturesModule["config"]["rewardNum"]["value"]) {
      jlqyConfig.value["reward"] = MC_SpriteVenturesModule["config"]["rewardNum"]["value"].split(",").map(Number);
    }

    if (MC_SpriteVenturesModule["config"] && MC_SpriteVenturesModule["config"]["gift"] && MC_SpriteVenturesModule["config"]["gift"]["value"]) {
      let arr = MC_SpriteVenturesModule["config"]["gift"]["value"].split("|");
      for (let i = 0; i < arr.length; i++) {
        let brr = arr[i].split(",");
        let it = {
          name: brr[1],
          label: brr[1],
          value: Number(brr[0]),
          limit: Number(brr[4]),
          price: Number(brr[3]),
          type: Number(brr[2])
        }
        if (brr[2] != 4) {
          jlqyConfig.value["libao"].push(it);
        }
      }
    }

    if (MC_SpriteVenturesModule["config"] && MC_SpriteVenturesModule["config"]["goods"] && MC_SpriteVenturesModule["config"]["goods"]["value"]) {
      let arr = MC_SpriteVenturesModule["config"]["goods"]["value"].split("|");
      for (let i = 0; i < arr.length; i++) {
        let brr = arr[i].split(",");
        let it = {
          name: brr[7] + "x" + brr[8],
          label: brr[7] + "x" + brr[8],
          value: Number(brr[0]),
          limit: Number(brr[4]),
          price: Number(brr[3]),
          type: Number(brr[10])
        }
        jlqyConfig.value["goods"].push(it);
      }
    }

    if (MC_SpriteVenturesModule["config"] && MC_SpriteVenturesModule["config"]["task"] && MC_SpriteVenturesModule["config"]["task"]["value"]) {
      let arr = MC_SpriteVenturesModule["config"]["task"]["value"].split("|");
      for (let i = 0; i < arr.length; i++) {
        let brr = arr[i].split(",");
        let desc = "▶" + brr[2].replace(/\d+[百千万亿]?/, "多少");
        let tid = brr[brr.length - 1];
        if (!(tid in jlqyConfig.value["task"]["list"])) {
          jlqyConfig.value["task"]["index"].push(tid);
          jlqyConfig.value["task"]["list"][tid] = {
            desc: desc,
            list: []
          }
        }
        jlqyConfig.value["task"]["list"][tid]["list"].push({index: Number(brr[0]), limit: Number(brr[1])});
      }
    }
  }

  jlqy_qyexcs.value = jlqyConfig.value["goods"].filter(a => a["type"] == 1);
  jlqy_hyexcs.value = jlqyConfig.value["goods"].filter(a => a["type"] == 2);
});
/*获取数据结束*/

/*页面内容开始*/
// 几点以后开始执行(默认12点)
// work_hour
// 看清楚,填1~22之间的一个数

// [临时]自动处理农场摇钱树/手农周礼包/老农罐头工坊
const linshi_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 自动打开牧场福袋
const openfudai_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 牧场家族自动签到
const family_sign_Options = [
  {label: "否", value: 0},
  {label: "普通签到", value: 1},
  {label: "粮票签到", value: 2}
]

// 自动领取牧场家族任务奖励
const task_get_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 牧场家族商店兑换
// shop_exc
// 物品名称(多个用,分隔; 比如结义帖,玄铁石)

// 自动领取精灵花园0级领主每日礼包
const lingzhugift_get_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 自动处理精灵花园金钻树
const goldtree_Options = [
  {label: "收取", value: 1},
  {label: "普通升级", value: 2},
  {label: "加速升级", value: 3}
]

// 自动收取精灵表演场赞助箱
const sponsorbox_get_Options = [
  {label: "否", value: 0},
  {label: "仅收取", value: 1},
  {label: "收取并售出", value: 2}
]

// 自动领取精灵表演场每日任务和累计活跃点奖励
const dailygift_get_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 精灵宝库自动抽奖
const baokuchou_Options = [
  {label: "每日免费单抽", value: 1},
  {label: "星辉币单抽", value: 2},
  {label: "星辉币十连抽", value: 3}
]

// 奇幻商店自动抽奖
const qihuanchou_Options = [
  {label: "每日免费单抽", value: 1},
  {label: "服饰币单抽", value: 2},
  {label: "服饰币十连抽", value: 3}
]

// 放生精灵仓库低品质精灵
const jingling_release_Options = [
  {label: "C", value: 9010},
  {label: "B", value: 9009},
  {label: "A", value: 9008},
  {label: "A+", value: 9007},
  {label: "S", value: 9006},
  {label: "S+", value: 9005},
  {label: "售出放生奖励中的灵果", value: 0}
]

// 精灵商店购买
const jingling_shop_Options = [
  {label: "普通精灵玩具x3[金钻]", value: 523},
  {label: "初级进修辅导书x1[金钻VIP]", value: 524},
  {label: "初级进修辅导书x3[人气]", value: 535},
  {label: "精灵升级药水(小)x5[金钻]", value: 525},
  {label: "花园精华x3[金币]", value: 536},
  {label: "花园精华x3[金钻]", value: 528},
  {label: "小鱼苗x5[金钻]", value: 526},
  {label: "宠物时代x5[金钻]", value: 527},
  {label: "星辉硬币x1[奇遇币]", value: 529},
  {label: "小鱼苗x5[奇遇币]", value: 530},
  {label: "宠物时代x5[奇遇币]", value: 531},
  {label: "精灵升级药水(小)x10[奇遇币]", value: 532},
  {label: "普通精灵玩具x5[奇遇币]", value: 533},
  {label: "花园精华x5[奇遇币]", value: 534}
]

// 自动全部精灵玩耍
const all_play_do_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 自动完成投喂罐头任务
const feed_do_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 自动完成精灵升级任务
const uplv_do_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 自动完成精灵训练任务
const train_do_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 自动完成精灵玩耍任务
const play_do_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 自动完成精灵培训任务
const culture_do_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 指定花园场上的精灵
// hysprite_list
// 精灵id(多个用,分隔; 未填自动选等级最低)

// 自动完成精灵能力提升任务
const upbility_do_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 指定表演场里的精灵
// bycsprite_list
// 精灵id(多个用,分隔; 未填自动选能力最低)

// 兼做精灵奇遇以上任务
const qytask_do_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 兼做收获时光以上任务及领取奖励
const shiguang_do_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 收获时光商店兑换
// shiguang_exc
// 序号(多个用,分隔; 比如4,5,8,10)

// 兼做精灵联欢以上任务及领取奖励
const lianhuan_do_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 自动完成精灵每日比赛
const pk_do_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 指定表演赛场比赛精灵
// pk_jl1
// 精灵id(多个用,分隔; 未填自动选)

// 指定运动赛场比赛精灵
// pk_jl2
// 精灵id(多个用,分隔; 未填自动选)

// 指定外形赛场比赛精灵
// pk_jl3
// 精灵id(多个用,分隔; 未填自动选)

// 自动完成精灵竞技排位赛
const battle_do_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 指定排位赛编队1精灵
// bt_jl1
// 精灵id(多个用,分隔)

// 指定排位赛编队2精灵
// bt_jl2
// 精灵id(多个用,分隔)

// 指定排位赛编队3精灵
// bt_jl3
// 精灵id(多个用,分隔)

// 自动领取排位赛奖励
const battle_reward_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 精灵竞技排位赛荣耀殿堂自动点赞
const battle_like_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 自动领取月度福利任务奖励
const month_taskdraw_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 自动兑换月度福利积分奖励
const month_taskexc_Options = ydflrwexc

// 精灵奇遇
const jlqy_do_Options = [
  {label: "关", value: 0},
  {label: "开", value: 1}
]

// 精灵奇遇抽奖和领取累计奖励
const jlqy_chou_Options = [
  {label: "抽奖一次", value: 1},
  {label: "抽奖十次", value: 2},
  {label: "领取累计奖励", value: 3}
]

// 精灵奇遇奇遇商店兑换
const jlqy_qyexc_Options = jlqy_qyexcs

// 精灵奇遇活跃商店兑换
const jlqy_hyexc_Options = jlqy_hyexcs

// 精灵奇遇领取活跃任务奖励
const jlqy_gift_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]
/*页面内容结束*/

</script>

<template>
  <el-form>
    <!--  几点以后开始执行(默认12点)  -->
    <div>
      <el-text>几点以后开始执行(默认12点)</el-text>
      <el-input v-model="shark.rule.work_hour" style="width: 240px" placeholder="看清楚,填1~22之间的一个数" clearable/>
    </div>
    <br/>

    <!--  [临时]自动处理农场摇钱树/手农周礼包/老农罐头工坊  -->
    <div>
      <el-text>[临时]自动处理农场摇钱树/手农周礼包/老农罐头工坊</el-text>
      <el-select v-model="shark.rule.linshi" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in linshi_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  自动打开牧场福袋  -->
    <div>
      <el-text>自动打开牧场福袋</el-text>
      <el-select v-model="shark.rule.openfudai" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in openfudai_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  牧场家族自动签到  -->
    <div>
      <el-text>牧场家族自动签到</el-text>
      <el-select v-model="shark.rule.family_sign" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in family_sign_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  自动领取牧场家族任务奖励  -->
    <div>
      <el-text>自动领取牧场家族任务奖励</el-text>
      <el-select v-model="shark.rule.task_get" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in task_get_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  牧场家族商店兑换  -->
    <div>
      <el-text>牧场家族商店兑换</el-text>
      <el-input v-model="shark.rule.shop_exc" style="width: 240px"
                placeholder="物品名称(多个用,分隔; 比如结义帖,玄铁石)" clearable/>
    </div>
    <br/>

    <!--  自动领取精灵花园0级领主每日礼包  -->
    <div>
      <el-text>自动领取精灵花园0级领主每日礼包</el-text>
      <el-select v-model="shark.rule.lingzhugift_get" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in lingzhugift_get_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  自动处理精灵花园金钻树  -->
    <div>
      <el-text>自动处理精灵花园金钻树</el-text>
      <br/>
      <el-select v-model="shark.rule.goldtree" multiple placeholder="否" style="width: 240px">
        <el-option
            v-for="item in goldtree_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  自动收取精灵表演场赞助箱  -->
    <div>
      <el-text>自动收取精灵表演场赞助箱</el-text>
      <el-select v-model="shark.rule.sponsorbox_get" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in sponsorbox_get_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  自动领取精灵表演场每日任务和累计活跃点奖励  -->
    <div>
      <el-text>自动领取精灵表演场每日任务和累计活跃点奖励</el-text>
      <el-select v-model="shark.rule.dailygift_get" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in dailygift_get_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  精灵宝库自动抽奖  -->
    <div>
      <el-text>精灵宝库自动抽奖</el-text>
      <br/>
      <el-select v-model="shark.rule.baokuchou" multiple placeholder="否" style="width: 240px">
        <el-option
            v-for="item in baokuchou_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  奇幻商店自动抽奖  -->
    <div>
      <el-text>奇幻商店自动抽奖</el-text>
      <br/>
      <el-select v-model="shark.rule.qihuanchou" multiple placeholder="否" style="width: 240px">
        <el-option
            v-for="item in qihuanchou_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  放生精灵仓库低品质精灵  -->
    <div>
      <el-text>放生精灵仓库低品质精灵</el-text>
      <br/>
      <el-select v-model="shark.rule.jingling_release" multiple placeholder="可多选" style="width: 240px">
        <el-option
            v-for="item in jingling_release_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
      <el-tooltip effect="dark" content="精灵少的不要开启" placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  精灵商店购买  -->
    <div>
      <el-text>精灵商店购买</el-text>
      <br/>
      <el-select v-model="shark.rule.jingling_shop" multiple placeholder="可多选" style="width: 240px">
        <el-option
            v-for="item in jingling_shop_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  自动全部精灵玩耍  -->
    <div>
      <el-text>自动全部精灵玩耍</el-text>
      <el-select v-model="shark.rule.all_play_do" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in all_play_do_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  自动完成投喂罐头任务  -->
    <div>
      <el-text>自动完成投喂罐头任务</el-text>
      <el-select v-model="shark.rule.feed_do" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in feed_do_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
      <el-tooltip effect="dark" content="仅使用工坊有机罐头" placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  自动完成精灵升级任务  -->
    <div>
      <el-text>自动完成精灵升级任务</el-text>
      <el-select v-model="shark.rule.uplv_do" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in uplv_do_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  自动完成精灵训练任务  -->
    <div>
      <el-text>自动完成精灵训练任务</el-text>
      <el-select v-model="shark.rule.train_do" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in train_do_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  自动完成精灵玩耍任务  -->
    <div>
      <el-text>自动完成精灵玩耍任务</el-text>
      <el-select v-model="shark.rule.play_do" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in play_do_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  自动完成精灵培训任务  -->
    <div>
      <el-text>自动完成精灵培训任务</el-text>
      <el-select v-model="shark.rule.culture_do" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in culture_do_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  指定花园场上的精灵  -->
    <div>
      <el-text>指定花园场上的精灵</el-text>
      <el-input v-model="shark.rule.hysprite_list" style="width: 240px"
                placeholder="精灵id(多个用,分隔; 未填自动选等级最低)" clearable/>
      <el-tooltip effect="dark" content="用于做任务" placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  自动完成精灵能力提升任务  -->
    <div>
      <el-text>自动完成精灵能力提升任务</el-text>
      <el-select v-model="shark.rule.upbility_do" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in upbility_do_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  指定表演场里的精灵  -->
    <div>
      <el-text>指定表演场里的精灵</el-text>
      <el-input v-model="shark.rule.bycsprite_list" style="width: 240px"
                placeholder="精灵id(多个用,分隔; 未填自动选能力最低)" clearable/>
      <el-tooltip effect="dark" content="用于做任务" placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  兼做精灵奇遇以上任务  -->
    <div>
      <el-text>兼做精灵奇遇以上任务</el-text>
      <el-select v-model="shark.rule.qytask_do" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in qytask_do_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  兼做收获时光以上任务及领取奖励  -->
    <div>
      <el-text>兼做收获时光以上任务及领取奖励</el-text>
      <el-select v-model="shark.rule.shiguang_do" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in shiguang_do_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  收获时光商店兑换  -->
    <div>
      <el-text>收获时光商店兑换</el-text>
      <el-input v-model="shark.rule.shiguang_exc" style="width: 240px" placeholder="序号(多个用,分隔; 比如4,5,8,10)"
                clearable/>
    </div>
    <br/>

    <!--  兼做精灵联欢以上任务及领取奖励  -->
    <div>
      <el-text>兼做精灵联欢以上任务及领取奖励</el-text>
      <el-select v-model="shark.rule.lianhuan_do" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in lianhuan_do_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  自动完成精灵每日比赛  -->
    <div>
      <el-text>自动完成精灵每日比赛</el-text>
      <el-select v-model="shark.rule.pk_do" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in pk_do_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  指定表演赛场比赛精灵  -->
    <div>
      <el-text>指定表演赛场比赛精灵</el-text>
      <el-input v-model="shark.rule.pk_jl1" style="width: 240px" placeholder="精灵id(多个用,分隔; 未填自动选)"
                clearable/>
    </div>
    <br/>

    <!--  指定运动赛场比赛精灵  -->
    <div>
      <el-text>指定运动赛场比赛精灵</el-text>
      <el-input v-model="shark.rule.pk_jl2" style="width: 240px" placeholder="精灵id(多个用,分隔; 未填自动选)"
                clearable/>
    </div>
    <br/>

    <!--  指定外形赛场比赛精灵  -->
    <div>
      <el-text>指定外形赛场比赛精灵</el-text>
      <el-input v-model="shark.rule.pk_jl3" style="width: 240px" placeholder="精灵id(多个用,分隔; 未填自动选)"
                clearable/>
    </div>
    <br/>

    <!--  自动完成精灵竞技排位赛  -->
    <div>
      <el-text>自动完成精灵竞技排位赛</el-text>
      <el-select v-model="shark.rule.battle_do" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in battle_do_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
      <el-tooltip effect="dark" content="如果未指定上阵编队的精灵则会自动选择" placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  指定排位赛编队1精灵  -->
    <div>
      <el-text>指定排位赛编队1精灵</el-text>
      <el-input v-model="shark.rule.bt_jl1" style="width: 240px" placeholder="精灵id(多个用,分隔)" clearable/>
    </div>
    <br/>

    <!--  指定排位赛编队2精灵  -->
    <div>
      <el-text>指定排位赛编队2精灵</el-text>
      <el-input v-model="shark.rule.bt_jl2" style="width: 240px" placeholder="精灵id(多个用,分隔)" clearable/>
    </div>
    <br/>

    <!--  指定排位赛编队3精灵  -->
    <div>
      <el-text>指定排位赛编队3精灵</el-text>
      <el-input v-model="shark.rule.bt_jl3" style="width: 240px" placeholder="精灵id(多个用,分隔)" clearable/>
    </div>
    <br/>

    <!--  自动领取排位赛奖励  -->
    <div>
      <el-text>自动领取排位赛奖励</el-text>
      <el-select v-model="shark.rule.battle_reward" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in battle_reward_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  精灵竞技排位赛荣耀殿堂自动点赞  -->
    <div>
      <el-text>精灵竞技排位赛荣耀殿堂自动点赞</el-text>
      <el-select v-model="shark.rule.battle_like" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in battle_like_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
      <el-tooltip effect="dark" content="需开启自动完成精灵竞技排位赛" placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  自动领取月度福利任务奖励  -->
    <div>
      <el-text>自动领取月度福利任务奖励</el-text>
      <el-select v-model="shark.rule.month_taskdraw" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in month_taskdraw_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  自动兑换月度福利积分奖励  -->
    <div>
      <el-text>自动兑换月度福利积分奖励</el-text>
      <br/>
      <el-select v-model="shark.rule.month_taskexc" multiple placeholder="否" style="width: 240px">
        <el-option
            v-for="item in month_taskexc_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
      <el-tooltip effect="dark" content="每月最后一天20点后兑换" placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  精灵奇遇  -->
    <div>
      <el-text>精灵奇遇</el-text>
      <el-select v-model="shark.rule.jlqy_do" placeholder="关" style="width: 240px">
        <el-option
            v-for="item in jlqy_do_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  精灵奇遇抽奖和领取累计奖励  -->
    <div>
      <el-text>精灵奇遇抽奖和领取累计奖励</el-text>
      <br/>
      <el-select v-model="shark.rule.jlqy_chou" multiple placeholder="关" style="width: 240px">
        <el-option
            v-for="item in jlqy_chou_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  精灵奇遇奇遇商店兑换  -->
    <div>
      <el-text>精灵奇遇奇遇商店兑换</el-text>
      <br/>
      <el-select v-model="shark.rule.jlqy_qyexc" multiple placeholder="无" style="width: 240px">
        <el-option
            v-for="item in jlqy_qyexc_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
      <el-tooltip effect="dark" content="活动最后一天20点后兑换" placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  精灵奇遇活跃商店兑换  -->
    <div>
      <el-text>精灵奇遇活跃商店兑换</el-text>
      <br/>
      <el-select v-model="shark.rule.jlqy_hyexc" multiple placeholder="无" style="width: 240px">
        <el-option
            v-for="item in jlqy_hyexc_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
      <el-tooltip effect="dark" content="活动最后一天20点后兑换" placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  精灵奇遇领取活跃任务奖励  -->
    <div>
      <el-text>精灵奇遇领取活跃任务奖励</el-text>
      <el-select v-model="shark.rule.jlqy_gift" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in jlqy_gift_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>
  </el-form>
</template>
<style scoped></style>
