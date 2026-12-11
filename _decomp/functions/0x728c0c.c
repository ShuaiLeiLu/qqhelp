// rea decompile_all
// name: FUN_00728c0c
// address: 0x728c0c
// body: available
// range: 0x728c0c-0x728dbe inclusive
// range: 0x728dc9-0x728e39 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x728c38 (push 0x728e3a followed by fs-segment stack chaining); handler 0x728e3a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x728c4d (push 0x728dbf followed by fs-segment stack chaining); handler 0x728dbf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00728c0c(void)

{
  int *piVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  char cVar4;
  int iVar5;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  uint uVar6;
  int *unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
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
  
  local_10 = 7;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = (undefined1 *)0x728c2d;
  FUN_00405e38(local_c + -0x10,PTR_DAT_005e580c);
  local_24 = &LAB_00728e3a;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_8 = 0;
  uVar6 = 0;
  local_30 = &LAB_00728dbf;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = 0x728c64;
  local_2c = local_c + 8;
  local_20 = local_c + 8;
  cVar4 = FUN_005e5b6c(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x10) + 0x310),local_c + -0x10)
  ;
  if (cVar4 != '\0') {
    do {
      local_38 = 0x728c7a;
      (**(code **)(*unaff_ESI + 0x8c))(unaff_ESI,&local_20);
      local_38 = 0x728c85;
      FUN_005e5b04(local_20,local_c);
      local_38 = 0x728c90;
      FUN_00405564(&local_10,unaff_EDI);
      local_38 = 0x728ca0;
      FUN_004055e8(&local_28,local_10,s__seed_num_00728e54);
      local_38 = 0x728cab;
      FUN_00405b74(&local_24,local_28);
      piVar1 = *(int **)(*(int *)(in_stack_00000004 + -0x10) + 0x310);
      local_38 = 0x728cbf;
      iVar5 = (**(code **)(*piVar1 + 0x34))(piVar1,local_24);
      if (extraout_EDX == 0) {
        if (iVar5 != 0) {
LAB_00728cd4:
          local_38 = 0x728cde;
          iVar5 = FUN_0040d250(local_10,0);
          if (iVar5 < 0xe) {
            local_38 = 0x728cf7;
            FUN_004055e8(&local_30,local_10,s__croptype_00728e68);
            local_38 = 0x728d02;
            FUN_00405b74(&local_2c,local_30);
            local_38 = 0x728d11;
            iVar5 = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                              (*(int **)PTR_DAT_00786550,local_2c);
            if ((extraout_EDX_00 == 0) && (iVar5 == 1)) {
              local_38 = 0x728d2f;
              FUN_004055e8(&local_38,local_10,s__addNum_00728e7c);
              uVar2 = local_38;
              local_38 = 0x728d3a;
              FUN_00405b74(&local_34,uVar2);
              local_38 = 0x728d49;
              local_3c = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                                   (*(int **)PTR_DAT_00786550,local_34);
              if ((int)uVar6 >> 0x1f == extraout_EDX_01) {
                if (uVar6 <= local_3c) {
LAB_00728d61:
                  local_38 = 0x728d6e;
                  local_8 = FUN_0040d250(local_10,1);
                  local_38 = 0x728d81;
                  FUN_004055e8(&local_40,local_10,s__addNum_00728e7c);
                  local_38 = 0x728d8c;
                  FUN_00405b74(&local_3c,local_40);
                  local_38 = 0x728d9b;
                  uVar6 = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                                    (*(int **)PTR_DAT_00786550,local_3c);
                }
              }
              else if ((int)uVar6 >> 0x1f <= extraout_EDX_01) goto LAB_00728d61;
            }
          }
        }
      }
      else if (0 < extraout_EDX) goto LAB_00728cd4;
      local_38 = 0x728da5;
      cVar4 = FUN_005e5c14(local_c + -0x10);
    } while (cVar4 != '\0');
    local_38 = 0x728db5;
    FUN_005e5c8c(local_c + -0x10);
  }
  puVar3 = local_20;
  *in_FS_OFFSET = local_34;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_00728e41;
  local_24 = (undefined1 *)0x728dde;
  FUN_004052dc(&local_40,local_28,puVar3);
  local_24 = (undefined1 *)0x728de6;
  FUN_004059e8(&local_3c);
  local_24 = (undefined1 *)0x728dee;
  FUN_004052dc(&local_38);
  local_24 = (undefined1 *)0x728df6;
  FUN_004059e8(&local_34);
  local_24 = (undefined1 *)0x728dfe;
  FUN_004052dc(&local_30);
  local_24 = (undefined1 *)0x728e06;
  FUN_004059e8(&local_2c);
  local_24 = (undefined1 *)0x728e0e;
  FUN_004052dc(&local_28);
  local_24 = (undefined1 *)0x728e1b;
  FUN_00405a00(&local_24,2);
  local_24 = (undefined1 *)0x728e29;
  FUN_00405f08(local_c + -0x10,PTR_DAT_005e580c);
  local_24 = (undefined1 *)0x728e31;
  FUN_004052dc(&local_10);
  local_24 = (undefined1 *)0x728e39;
  FUN_00407300(local_c);
  return;
}

