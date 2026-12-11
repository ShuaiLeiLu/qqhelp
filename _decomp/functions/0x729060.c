// rea decompile_all
// name: FUN_00729060
// address: 0x729060
// body: available
// range: 0x729060-0x72924b inclusive
// range: 0x729256-0x7292d6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72908e (push 0x7292d7 followed by fs-segment stack chaining); handler 0x7292d7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7290a3 (push 0x72924c followed by fs-segment stack chaining); handler 0x72924c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00729060(uint param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  char cVar4;
  int iVar5;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  uint uVar6;
  int *unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  uint local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  int local_10;
  undefined1 local_c [4];
  undefined4 local_8;
  
  local_10 = 8;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = (undefined1 *)0x729083;
  FUN_00405e38(local_c + -0x10,PTR_DAT_005e580c);
  local_24 = &LAB_007292d7;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_8 = 0;
  uVar6 = 0;
  local_30 = &LAB_0072924c;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = 0x7290ba;
  local_2c = local_c + 8;
  local_20 = local_c + 8;
  cVar4 = FUN_005e5b6c(*(undefined4 *)(*(int *)(param_4 + -0x10) + 0x310),local_c + -0x10);
  if (cVar4 != '\0') {
    do {
      local_38 = 0x7290d0;
      (**(code **)(*unaff_ESI + 0x8c))(unaff_ESI,&local_20);
      local_38 = 0x7290db;
      FUN_005e5b04(local_20,local_c);
      local_38 = 0x7290e6;
      FUN_00405564(&local_10,unaff_EDI);
      local_38 = 0x7290f6;
      FUN_004055e8(&local_28,local_10,s__crop_num_007292f0);
      local_38 = 0x729101;
      FUN_00405b74(&local_24,local_28);
      piVar1 = *(int **)(*(int *)(param_4 + -0x10) + 0x310);
      local_38 = 0x729115;
      iVar5 = (**(code **)(*piVar1 + 0x34))(piVar1,local_24);
      if (extraout_EDX == 0) {
        if (iVar5 != 0) {
LAB_0072912a:
          local_38 = 0x72913a;
          FUN_004055e8(&local_30,local_10,s__croptype_00729304);
          local_38 = 0x729145;
          FUN_00405b74(&local_2c,local_30);
          local_38 = 0x729154;
          iVar5 = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                            (*(int **)PTR_DAT_00786550,local_2c);
          if ((extraout_EDX_00 == 0) && (iVar5 == 2)) {
            local_38 = 0x729176;
            FUN_004055e8(&local_38,local_10,s__addNum_00729318);
            uVar2 = local_38;
            local_38 = 0x729181;
            FUN_00405b74(&local_34,uVar2);
            local_38 = 0x729190;
            local_3c = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                                 (*(int **)PTR_DAT_00786550,local_34);
            if ((int)uVar6 >> 0x1f == extraout_EDX_01) {
              if (uVar6 <= local_3c) {
LAB_007291ac:
                local_38 = 0x7291bc;
                FUN_004055e8(&local_40,local_10,s__addNum_00729318);
                local_38 = 0x7291c7;
                FUN_00405b74(&local_3c,local_40);
                local_38 = 0x7291d6;
                local_3c = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                                     (*(int **)PTR_DAT_00786550,local_3c);
                if ((int)param_1 >> 0x1f == extraout_EDX_02) {
                  if (local_3c <= param_1) {
LAB_007291ee:
                    local_38 = 0x7291fb;
                    local_8 = FUN_0040d250(local_10,4);
                    local_38 = 0x72920e;
                    FUN_004055e8(&local_48,local_10,s__addNum_00729318);
                    local_38 = 0x729219;
                    FUN_00405b74(&local_44,local_48);
                    local_38 = 0x729228;
                    uVar6 = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                                      (*(int **)PTR_DAT_00786550,local_44);
                  }
                }
                else if (extraout_EDX_02 <= (int)param_1 >> 0x1f) goto LAB_007291ee;
              }
            }
            else if ((int)uVar6 >> 0x1f <= extraout_EDX_01) goto LAB_007291ac;
          }
        }
      }
      else if (0 < extraout_EDX) goto LAB_0072912a;
      local_38 = 0x729232;
      cVar4 = FUN_005e5c14(local_c + -0x10);
    } while (cVar4 != '\0');
    local_38 = 0x729242;
    FUN_005e5c8c(local_c + -0x10);
  }
  puVar3 = local_20;
  *in_FS_OFFSET = local_34;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_007292de;
  local_24 = (undefined1 *)0x72926b;
  FUN_004052dc(&local_48,local_28,puVar3);
  local_24 = (undefined1 *)0x729273;
  FUN_004059e8(&local_44);
  local_24 = (undefined1 *)0x72927b;
  FUN_004052dc(&local_40);
  local_24 = (undefined1 *)0x729283;
  FUN_004059e8(&local_3c);
  local_24 = (undefined1 *)0x72928b;
  FUN_004052dc(&local_38);
  local_24 = (undefined1 *)0x729293;
  FUN_004059e8(&local_34);
  local_24 = (undefined1 *)0x72929b;
  FUN_004052dc(&local_30);
  local_24 = (undefined1 *)0x7292a3;
  FUN_004059e8(&local_2c);
  local_24 = (undefined1 *)0x7292ab;
  FUN_004052dc(&local_28);
  local_24 = (undefined1 *)0x7292b8;
  FUN_00405a00(&local_24,2);
  local_24 = (undefined1 *)0x7292c6;
  FUN_00405f08(local_c + -0x10,PTR_DAT_005e580c);
  local_24 = (undefined1 *)0x7292ce;
  FUN_004052dc(&local_10);
  local_24 = (undefined1 *)0x7292d6;
  FUN_00407300(local_c);
  return;
}

