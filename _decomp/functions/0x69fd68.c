// rea decompile_all
// name: FUN_0069fd68
// address: 0x69fd68
// body: available
// range: 0x69fd68-0x69ff93 inclusive
// range: 0x69ff9e-0x69ffe9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69fda1 (push 0x69ffea followed by fs-segment stack chaining); handler 0x69ffea lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69fdc5 (push 0x69ff94 followed by fs-segment stack chaining); handler 0x69ff94 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0069fd68(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int extraout_EDX;
  int extraout_EDX_00;
  int *in_FS_OFFSET;
  undefined4 *puVar4;
  int iStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined1 *local_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined4 local_70;
  undefined4 local_6c;
  undefined1 local_68;
  int local_64;
  undefined1 local_60;
  int local_5c;
  undefined1 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [8];
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_30;
  int local_28;
  int local_1c;
  int *local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_70 = 0;
  local_54 = 0;
  local_50 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_80 = (undefined1 *)0x69fd96;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_84 = &LAB_0069ffea;
  local_88 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_88;
  local_5 = 0;
  puStack_80 = local_4c + 0x48;
  if (*(char *)(DAT_0078d9f8 + 0x1bc) == '\0') {
    puStack_90 = &LAB_0069ff94;
    iStack_94 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)&iStack_94;
    puStack_8c = local_4c + 0x48;
    puStack_80 = local_4c + 0x48;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_BuyHighFeed_006a0048,
                 s_http___mc__s_qq_com_cgi_bin_cgi__006a0008);
    local_44 = 0;
    local_40 = 0;
    local_3c = 0;
    local_38 = 0;
    local_1c = param_4;
    local_30 = param_2;
    local_28 = param_3;
    iVar2 = FUN_00699a88(*(undefined4 *)PTR_DAT_007872fc,param_2);
    if (iVar2 == 0) {
      *in_FS_OFFSET = iStack_94;
    }
    else {
      puVar4 = &local_c;
      FUN_0069a0c4(param_1,0x16,local_4c,puVar4,1);
      FUN_00405b74(&local_50,local_c);
      FUN_005e5b04(local_50,&local_10);
      if (param_3 == 6) {
        iVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_code_006a0058);
        if ((extraout_EDX == 0) && (iVar2 == 1)) {
          local_5 = 1;
          FUN_006e23a0(PTR_DAT_006cc7a8,&DAT_006a006c,0xff);
        }
      }
      else {
        iVar3 = FUN_004058e0(&DAT_006a0090,local_c);
        if (iVar3 < 1) {
          iVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_code_006a0058);
          if ((extraout_EDX_00 == 0) && (iVar3 == 1)) {
            local_5 = 1;
            if (param_3 == 1) {
              local_6c = *(undefined4 *)(iVar2 + 0x20);
              local_68 = 0xb;
              local_64 = param_4;
              local_60 = 0;
              local_5c = *(int *)(iVar2 + 0x10) * param_4;
              local_58 = 0;
              FUN_0040e878(&DAT_006a00e4,&local_6c,2,&local_54);
              FUN_006e23a0(PTR_DAT_006cc7a8,local_54,0xff);
            }
            else if (param_3 == 5) {
              local_6c = *(undefined4 *)(iVar2 + 0x20);
              local_68 = 0xb;
              local_64 = param_4;
              local_60 = 0;
              local_5c = *(int *)(iVar2 + 8) * param_4;
              local_58 = 0;
              FUN_0040e878(&DAT_006a0108,&local_6c,2,&local_70);
              FUN_006e23a0(PTR_DAT_006cc7a8,local_70,0xff);
            }
          }
        }
        else {
          FUN_006b7c94(DAT_0078d9f8,1);
          FUN_006e23a0(PTR_DAT_006cc7a8,&DAT_006a009c,0xff);
        }
      }
      iVar2 = iStack_94;
      *in_FS_OFFSET = (int)puVar4;
      iStack_94 = 0x69ffa6;
      FUN_00407300(&local_10,puVar4,iVar2);
    }
  }
  puVar1 = local_88;
  *in_FS_OFFSET = (int)puStack_90;
  local_88 = &LAB_0069fff1;
  puStack_8c = (undefined1 *)0x69ffbb;
  FUN_004052dc(&local_70,puStack_90,puVar1);
  puStack_8c = (undefined1 *)0x69ffc3;
  FUN_004052dc(&local_54);
  puStack_8c = (undefined1 *)0x69ffcb;
  FUN_004059e8(&local_50);
  puStack_8c = (undefined1 *)0x69ffd9;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_8c = (undefined1 *)0x69ffe1;
  FUN_00407300(&local_10);
  puStack_8c = (undefined1 *)0x69ffe9;
  FUN_004052dc(&local_c);
  return;
}

