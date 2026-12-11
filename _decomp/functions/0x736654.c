// rea decompile_all
// name: FUN_00736654
// address: 0x736654
// body: available
// range: 0x736654-0x73683f inclusive
// range: 0x73684a-0x7368ca inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x736682 (push 0x7368cb followed by fs-segment stack chaining); handler 0x7368cb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x736697 (push 0x736840 followed by fs-segment stack chaining); handler 0x736840 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00736654(uint param_1,undefined4 param_2,undefined4 param_3,int param_4)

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
  local_20 = (undefined1 *)0x736677;
  FUN_00405e38(local_c + -0x10,PTR_DAT_005e580c);
  local_24 = &LAB_007368cb;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_8 = 0;
  uVar6 = 0;
  local_30 = &LAB_00736840;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = 0x7366ae;
  local_2c = local_c + 8;
  local_20 = local_c + 8;
  cVar4 = FUN_005e5b6c(*(undefined4 *)(*(int *)(param_4 + -4) + 0x310),local_c + -0x10);
  if (cVar4 != '\0') {
    do {
      local_38 = 0x7366c4;
      (**(code **)(*unaff_ESI + 0x8c))(unaff_ESI,&local_20);
      local_38 = 0x7366cf;
      FUN_005e5b04(local_20,local_c);
      local_38 = 0x7366da;
      FUN_00405564(&local_10,unaff_EDI);
      local_38 = 0x7366ea;
      FUN_004055e8(&local_28,local_10,s__crop_num_007368e4);
      local_38 = 0x7366f5;
      FUN_00405b74(&local_24,local_28);
      piVar1 = *(int **)(*(int *)(param_4 + -4) + 0x310);
      local_38 = 0x736709;
      iVar5 = (**(code **)(*piVar1 + 0x34))(piVar1,local_24);
      if (extraout_EDX == 0) {
        if (iVar5 != 0) {
LAB_0073671e:
          local_38 = 0x73672e;
          FUN_004055e8(&local_30,local_10,s__croptype_007368f8);
          local_38 = 0x736739;
          FUN_00405b74(&local_2c,local_30);
          local_38 = 0x736748;
          iVar5 = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                            (*(int **)PTR_DAT_00786550,local_2c);
          if ((extraout_EDX_00 == 0) && (iVar5 == 2)) {
            local_38 = 0x73676a;
            FUN_004055e8(&local_38,local_10,s__addNum_0073690c);
            uVar2 = local_38;
            local_38 = 0x736775;
            FUN_00405b74(&local_34,uVar2);
            local_38 = 0x736784;
            local_3c = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                                 (*(int **)PTR_DAT_00786550,local_34);
            if ((int)uVar6 >> 0x1f == extraout_EDX_01) {
              if (uVar6 < local_3c) {
LAB_007367a0:
                local_38 = 0x7367b0;
                FUN_004055e8(&local_40,local_10,s__addNum_0073690c);
                local_38 = 0x7367bb;
                FUN_00405b74(&local_3c,local_40);
                local_38 = 0x7367ca;
                local_3c = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                                     (*(int **)PTR_DAT_00786550,local_3c);
                if ((int)param_1 >> 0x1f == extraout_EDX_02) {
                  if (local_3c <= param_1) {
LAB_007367e2:
                    local_38 = 0x7367ef;
                    local_8 = FUN_0040d250(local_10,4);
                    local_38 = 0x736802;
                    FUN_004055e8(&local_48,local_10,s__addNum_0073690c);
                    local_38 = 0x73680d;
                    FUN_00405b74(&local_44,local_48);
                    local_38 = 0x73681c;
                    uVar6 = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                                      (*(int **)PTR_DAT_00786550,local_44);
                  }
                }
                else if (extraout_EDX_02 <= (int)param_1 >> 0x1f) goto LAB_007367e2;
              }
            }
            else if ((int)uVar6 >> 0x1f < extraout_EDX_01) goto LAB_007367a0;
          }
        }
      }
      else if (0 < extraout_EDX) goto LAB_0073671e;
      local_38 = 0x736826;
      cVar4 = FUN_005e5c14(local_c + -0x10);
    } while (cVar4 != '\0');
    local_38 = 0x736836;
    FUN_005e5c8c(local_c + -0x10);
  }
  puVar3 = local_20;
  *in_FS_OFFSET = local_34;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_007368d2;
  local_24 = (undefined1 *)0x73685f;
  FUN_004052dc(&local_48,local_28,puVar3);
  local_24 = (undefined1 *)0x736867;
  FUN_004059e8(&local_44);
  local_24 = (undefined1 *)0x73686f;
  FUN_004052dc(&local_40);
  local_24 = (undefined1 *)0x736877;
  FUN_004059e8(&local_3c);
  local_24 = (undefined1 *)0x73687f;
  FUN_004052dc(&local_38);
  local_24 = (undefined1 *)0x736887;
  FUN_004059e8(&local_34);
  local_24 = (undefined1 *)0x73688f;
  FUN_004052dc(&local_30);
  local_24 = (undefined1 *)0x736897;
  FUN_004059e8(&local_2c);
  local_24 = (undefined1 *)0x73689f;
  FUN_004052dc(&local_28);
  local_24 = (undefined1 *)0x7368ac;
  FUN_00405a00(&local_24,2);
  local_24 = (undefined1 *)0x7368ba;
  FUN_00405f08(local_c + -0x10,PTR_DAT_005e580c);
  local_24 = (undefined1 *)0x7368c2;
  FUN_004052dc(&local_10);
  local_24 = (undefined1 *)0x7368ca;
  FUN_00407300(local_c);
  return;
}

