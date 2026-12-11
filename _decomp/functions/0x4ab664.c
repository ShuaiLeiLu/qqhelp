// rea decompile_all
// name: FUN_004ab664
// address: 0x4ab664
// body: available
// range: 0x4ab664-0x4ab806 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ab689 (push 0x4ab807 followed by fs-segment stack chaining); handler 0x4ab807 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004ab664(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 *param_8,
                 undefined4 param_9,undefined4 param_10,undefined4 *param_11)

{
  undefined1 *puVar1;
  undefined4 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 *extraout_EDX;
  undefined1 *puVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  float10 fVar7;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 *local_2c;
  undefined4 *local_28;
  undefined4 local_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined1 auStack_e [2];
  undefined4 local_c;
  undefined4 local_8;
  
  puVar5 = auStack_e + 10;
  local_8 = 6;
  do {
    local_c = 0;
    local_8 = local_8 + -1;
  } while (local_8 != 0);
  LOCK();
  UNLOCK();
  uStack_1c._2_2_ = (undefined2)((uint)(auStack_e + 10) >> 0x10);
  puStack_20 = &LAB_004ab807;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  puVar1 = auStack_e + 10;
  if (*(char *)(param_1 + 0x217) == '\0') {
    *(undefined4 *)(param_1 + 0x228) = param_7;
    *(undefined4 **)(param_1 + 0x22c) = param_8;
    if (*(int *)PTR_DAT_007864fc != 0) {
      local_28 = &local_c;
      fVar7 = (float10)(int)param_11 / (float10)_DAT_004ab818;
      local_24 = SUB104(fVar7,0);
      puStack_20 = (undefined1 *)((unkuint10)fVar7 >> 0x20);
      uStack_1c._0_2_ = (undefined2)((unkuint10)fVar7 >> 0x40);
      local_2c = (undefined4 *)0x4ab6e2;
      FUN_004aaed8(6,auStack_e + -6,0);
      local_28 = (undefined4 *)0x4ab6f7;
      FUN_0045a1e0(*(undefined4 *)(*(int *)PTR_DAT_007864fc + 0x340),local_c);
      puVar5 = (undefined1 *)CONCAT22(uStack_1c._2_2_,(undefined2)uStack_1c);
    }
    uStack_1c = puVar5;
    if ((*(char *)(param_1 + 0x18c) == '\x01') && (param_11 != (undefined4 *)0x0)) {
      local_28 = (undefined4 *)0x4ab717;
      iVar4 = (**(code **)(**(int **)(param_1 + 0x21c) + 0x14))();
      if (1 < iVar4) {
        local_28 = &local_8;
        local_2c = (undefined4 *)0x4ab72d;
        iVar4 = FUN_0040559c(*(undefined4 *)(param_1 + 0x224));
        uVar6 = iVar4 == 5;
        local_2c = (undefined4 *)0x4ab742;
        FUN_004057fc(*(undefined4 *)(param_1 + 0x224),1);
        local_28 = (undefined4 *)0x4ab74d;
        FUN_0040db50(local_8,&local_2c);
        local_28 = (undefined4 *)0x4ab758;
        FUN_0040c810(local_2c,&local_28);
        local_2c = (undefined4 *)0x4ab76b;
        FUN_0047afb4(*(undefined4 *)PTR_DAT_007870d0,&local_38);
        local_2c = (undefined4 *)0x4ab776;
        FUN_0040db50(local_38,&local_34);
        local_2c = (undefined4 *)0x4ab781;
        FUN_0040c810(local_34,&local_30);
        puVar2 = local_28;
        local_28 = (undefined4 *)0x4ab78a;
        FUN_004056e8(puVar2,local_30);
        if (!(bool)uVar6) {
          local_28 = (undefined4 *)0x4ab794;
          cVar3 = FUN_0040d7ec(local_8);
          if (cVar3 != '\0') {
            local_28 = (undefined4 *)0x4ab7a0;
            local_2c = (undefined4 *)FUN_00480b10(local_8);
            *(bool *)param_4 =
                 (undefined4 *)((int)param_11 >> 0x1f) != extraout_EDX || param_11 != local_2c;
            local_28 = extraout_EDX;
          }
        }
      }
    }
    puVar1 = uStack_1c;
    if (*(short *)(param_1 + 0x1c2) != 0) {
      local_28 = param_11;
      local_2c = param_8;
      local_30 = param_7;
      local_34 = param_4;
      local_38 = 0x4ab7df;
      (**(code **)(param_1 + 0x1c0))
                (*(undefined4 *)(param_1 + 0x1c4),param_1,*(undefined4 *)(param_1 + 0x4c));
      puVar1 = uStack_1c;
    }
  }
  *in_FS_OFFSET = local_24;
  uStack_1c._0_2_ = 0xb80e;
  uStack_1c._2_2_ = 0x4a;
  puStack_20 = (undefined1 *)0x4ab7f9;
  FUN_00405300(&local_38,5,puVar1);
  puStack_20 = (undefined1 *)0x4ab806;
  FUN_00405300(&local_c,2);
  return;
}

