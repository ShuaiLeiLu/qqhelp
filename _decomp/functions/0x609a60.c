// rea decompile_all
// name: FUN_00609a60
// address: 0x609a60
// body: available
// range: 0x609a60-0x609cbd inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x609a8d (push 0x609cbe followed by fs-segment stack chaining); handler 0x609cbe lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00609a60(int param_1,undefined4 *param_2,undefined4 param_3,uint *param_4,uint *param_5,
                 int param_6)

{
  undefined1 *puVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18 [4];
  int local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_3c = local_18 + 0x14;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  puStack_40 = &LAB_00609cbe;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  param_2[3] = param_3;
  param_2[4] = param_6;
  local_c = param_3;
  local_8 = param_1;
  do {
    if ((int)param_2[4] < 1) {
      local_10 = param_6;
      goto LAB_00609ca3;
    }
    uVar2 = FUN_0042bac8(param_2[0xf]);
    if ((((int)*param_5 >> 0x1f == extraout_EDX && *param_5 == uVar2) && (0 < (int)param_2[4])) &&
       (param_2[1] == 0)) {
      (**(code **)(*(int *)param_2[0xf] + 0xc))((int *)param_2[0xf],&local_1c,4);
      uVar2 = FUN_0060834c(local_1c);
      uVar6 = uVar2 == (*param_4 ^ 0xffffffff);
      if (!(bool)uVar6) {
        local_10 = -1;
        FUN_004077e0(PTR_PTR_0078741c,&local_20);
        FUN_0060c364(*(undefined4 *)(local_8 + 0xc),PTR_DAT_00607530,local_20);
        goto LAB_00609ca3;
      }
      (**(code **)(*(int *)param_2[0xf] + 0xc))((int *)param_2[0xf],param_5,4);
      (**(code **)(*(int *)param_2[0xf] + 0xc))((int *)param_2[0xf],local_18,4);
      FUN_0040554c(&local_24,local_18,4);
      FUN_004056e8(local_24,&LAB_00609cdc);
      if (!(bool)uVar6) {
        FUN_004077e0(PTR_PTR_00786fe8,&local_28);
        FUN_0060c364(*(undefined4 *)(local_8 + 0xc),PTR_DAT_006075e8,local_28);
        local_10 = -1;
        goto LAB_00609ca3;
      }
      uVar2 = FUN_006082a4(0xffffffff,local_18,4);
      *param_4 = uVar2;
      iVar3 = FUN_0042bac8(param_2[0xf]);
      iVar4 = FUN_0060834c(*param_5);
      *param_5 = iVar3 + iVar4;
    }
    if (param_2[1] == 0) {
      uVar2 = FUN_0042bac8(param_2[0xf]);
      iVar3 = extraout_EDX_00 + (uint)(0xffff0000 < uVar2);
      iVar4 = (int)*param_5 >> 0x1f;
      if (iVar4 == iVar3) {
        if (*param_5 < uVar2 + 0xffff) goto LAB_00609beb;
LAB_00609c07:
        uVar5 = (**(code **)(*(int *)param_2[0xf] + 0xc))((int *)param_2[0xf],param_2[0xe],0xffff);
        param_2[1] = uVar5;
      }
      else {
        if (iVar3 <= iVar4) goto LAB_00609c07;
LAB_00609beb:
        iVar3 = FUN_0042bac8(param_2[0xf],uVar2 + 0xffff);
        uVar5 = (**(code **)(*(int *)param_2[0xf] + 0xc))
                          ((int *)param_2[0xf],param_2[0xe],*param_5 - iVar3);
        param_2[1] = uVar5;
      }
      uVar2 = FUN_006082a4(*param_4,param_2[0xe],param_2[1]);
      *param_4 = uVar2;
      if (param_2[1] == 0) {
        local_10 = param_6 - param_2[4];
        goto LAB_00609ca3;
      }
      *param_2 = param_2[0xe];
    }
    local_14 = FUN_006048a8(param_2,0);
  } while (-1 < local_14);
  local_10 = -1;
  FUN_004077e0(PTR_PTR_0078735c,&local_2c);
  FUN_004055a4(&local_2c,(&PTR_DAT_007853e0)[local_14]);
  FUN_0060c364(*(undefined4 *)(local_8 + 0xc),PTR_DAT_0060764c,local_2c);
LAB_00609ca3:
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_00609cc5;
  puStack_40 = (undefined1 *)0x609cbd;
  FUN_00405300(&local_2c,4,puVar1);
  return;
}

