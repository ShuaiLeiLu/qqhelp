// rea decompile_all
// name: FUN_0060cd88
// address: 0x60cd88
// body: available
// range: 0x60cd88-0x60d033 inclusive
// range: 0x60d054-0x60d0c4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x60cdab (push 0x60d0c5 followed by fs-segment stack chaining); handler 0x60d0c5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x60cff9 (push 0x60d034 followed by fs-segment stack chaining); handler 0x60d034 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0060cd88(int param_1,int *param_2)

{
  uint uVar1;
  bool bVar2;
  undefined1 *puVar3;
  char cVar4;
  int iVar5;
  undefined4 uVar6;
  undefined *puVar7;
  int *piVar8;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar9;
  int unaff_ESI;
  uint unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar10;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  int local_3c;
  int local_38;
  undefined4 local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  uint uVar11;
  uint uVar12;
  int local_10 [2];
  int local_8;
  
  local_20 = (undefined1 *)(local_10 + 3);
  local_10[0] = 8;
  do {
    local_10[0] = local_10[0] + -1;
  } while (local_10[0] != 0);
  local_24 = &LAB_0060d0c5;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  uVar10 = 1;
  local_2c = (undefined1 *)0x60cdbb;
  local_8 = param_1;
  FUN_0060c0fc(param_1);
  local_2c = (undefined1 *)0x60cdca;
  (**(code **)(*param_2 + 0xc))(param_2,local_10,8);
  local_2c = (undefined1 *)0x60cddc;
  FUN_00403a3c(local_10,&DAT_00785508,8);
  if ((bool)uVar10) {
    bVar2 = false;
    local_2c = (undefined1 *)0x60ce16;
    FUN_00608978(*(undefined4 *)(local_8 + 0x138),10);
    uVar11 = 0;
    do {
      uVar12 = uVar11 + 1;
      uVar1 = *(uint *)(*(int *)(local_8 + 0x138) + 8);
      if (uVar1 < uVar12) {
        local_2c = (undefined1 *)0x60ce32;
        FUN_00608978(*(int *)(local_8 + 0x138),uVar1 + 10);
      }
      local_2c = (undefined1 *)0x60ce41;
      iVar5 = (**(code **)(*param_2 + 0xc))(param_2,local_10 + -2,4);
      if (iVar5 == 0) {
        local_2c = (undefined1 *)0x60ce57;
        FUN_00608978(*(undefined4 *)(local_8 + 0x138),uVar11);
        local_2c = (undefined1 *)0x60ce64;
        FUN_004077e0(PTR_PTR_0078777c,&local_24);
        local_2c = (undefined1 *)0x60ce75;
        FUN_0060c364(local_8,PTR_DAT_006074d0,local_24);
      }
      local_2c = (undefined1 *)0x60ce7d;
      unaff_ESI = FUN_0060834c(unaff_ESI);
      local_2c = (undefined1 *)0x60ce8f;
      (**(code **)(*param_2 + 0xc))(param_2,local_10 + -3,4);
      uVar10 = uVar12 == 1;
      if ((bool)uVar10) {
        local_2c = (undefined1 *)0x60cea5;
        FUN_0040554c(&local_28,local_10 + -3,4);
        local_2c = (undefined1 *)0x60ceb2;
        FUN_004056e8(local_28,&DAT_0060d0dc);
        if (!(bool)uVar10) {
          local_2c = (undefined1 *)0x60cec6;
          FUN_00608978(*(undefined4 *)(local_8 + 0x138),uVar11);
          local_2c = (undefined1 *)0x60ced3;
          FUN_004077e0(PTR_PTR_00787480,&local_2c);
          puVar3 = local_2c;
          local_2c = (undefined1 *)0x60cee4;
          FUN_0060c364(local_8,PTR_DAT_0060776c,puVar3);
          goto LAB_0060d0aa;
        }
      }
      uVar10 = !bVar2;
      if ((bool)uVar10) {
LAB_0060cf0c:
        local_2c = (undefined1 *)0x60cf1c;
        FUN_0040554c(&local_34,local_10 + -3,4);
        local_2c = (undefined1 *)0x60cf29;
        FUN_004056e8(local_34,&DAT_0060d0fc);
        uVar9 = extraout_var_00;
        if ((bool)uVar10) goto LAB_0060cf2b;
        local_2c = (undefined1 *)0x60cf54;
        FUN_0040554c(&local_38,local_10 + -3,4);
        local_2c = (undefined1 *)0x60cf61;
        FUN_004056e8(local_38,&DAT_0060d0ec);
        if ((bool)uVar10) {
          bVar2 = true;
        }
        local_2c = (undefined1 *)0x60cf70;
        uVar6 = FUN_006084c0(local_8,unaff_EDI);
        local_2c = (undefined1 *)0x60cf84;
        FUN_00608964(*(undefined4 *)(local_8 + 0x138),uVar11,uVar6);
        local_2c = (undefined1 *)0x60cf96;
        FUN_006089bc(*(undefined4 *)(local_8 + 0x138),uVar11);
        local_2c = (undefined1 *)0x60cf9b;
        puVar7 = (undefined *)FUN_004042f0();
        if ((puVar7 == PTR_PTR_00607bc0) && ((unaff_EDI & 0x20) == 0)) {
          local_2c = (undefined1 *)0x60cfb9;
          FUN_0040554c(&local_3c,local_10 + -3,4);
          if (local_3c != 0) {
            local_2c = (undefined1 *)0x60cfd0;
            FUN_00608978(*(undefined4 *)(local_8 + 0x138),uVar12);
            local_2c = (undefined1 *)0x60cfdd;
            FUN_004077e0(PTR_PTR_00786b84,&local_40);
            local_2c = (undefined1 *)0x60cfee;
            FUN_0060c364(local_8,PTR_DAT_00607828,local_40);
          }
        }
        local_30 = &LAB_0060d034;
        local_34 = *in_FS_OFFSET;
        *in_FS_OFFSET = &local_34;
        local_3c = 0x60d012;
        local_38 = unaff_ESI;
        local_2c = (undefined1 *)(local_10 + 3);
        piVar8 = (int *)FUN_006089bc(*(undefined4 *)(local_8 + 0x138),uVar11);
        local_3c = 0x60d01c;
        cVar4 = (**(code **)(*piVar8 + 0xc))(piVar8,param_2,unaff_EDI);
        if (cVar4 == '\0') {
          *in_FS_OFFSET = local_34;
          break;
        }
        uVar10 = 1;
        *in_FS_OFFSET = local_34;
      }
      else {
        local_2c = (undefined1 *)0x60cefd;
        FUN_0040554c(&local_30,local_10 + -3,4);
        local_2c = (undefined1 *)0x60cf0a;
        FUN_004056e8(local_30,&DAT_0060d0ec);
        uVar9 = extraout_var;
        if (!(bool)uVar10) goto LAB_0060cf0c;
LAB_0060cf2b:
        uVar10 = unaff_ESI + 4 == 0;
        local_2c = (undefined1 *)0x60cf3f;
        (**(code **)(*param_2 + 0x14))(param_2,unaff_ESI + 4,CONCAT22(uVar9,1));
        uVar12 = uVar11;
      }
      local_2c = (undefined1 *)0x60d064;
      FUN_0040554c(&local_44,local_10 + -3,4);
      local_2c = (undefined1 *)0x60d071;
      FUN_004056e8(local_44,&LAB_0060d10c);
      uVar11 = uVar12;
    } while (!(bool)uVar10);
    local_2c = (undefined1 *)0x60d088;
    FUN_00608978(*(undefined4 *)(local_8 + 0x138),uVar12);
    if (!bVar2) {
      local_2c = (undefined1 *)0x60d099;
      FUN_004077e0(PTR_PTR_00786d1c,&local_48);
      local_2c = (undefined1 *)0x60d0aa;
      FUN_0060c364(local_8,PTR_DAT_00607958,local_48);
    }
  }
  else {
    local_2c = (undefined1 *)0x60cdeb;
    FUN_004077e0(PTR_PTR_0078713c,&local_20);
    local_2c = (undefined1 *)0x60cdfc;
    FUN_0060c364(local_8,PTR_DAT_00607708,local_20);
  }
LAB_0060d0aa:
  puVar3 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_0060d0cc;
  local_24 = (undefined1 *)0x60d0c4;
  FUN_00405300(&local_48,0xb,puVar3);
  return;
}

