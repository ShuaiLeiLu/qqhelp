// rea decompile_all
// name: FUN_004a7a6c
// address: 0x4a7a6c
// body: available
// range: 0x4a7a6c-0x4a7b23 inclusive
// range: 0x4a7b29-0x4a7d19 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a7abe (push 0x4a7d1a followed by fs-segment stack chaining); handler 0x4a7d1a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a7a6c(char *param_1,undefined1 *param_2,int param_3)

{
  uint *puVar1;
  undefined4 *puVar2;
  char cVar3;
  undefined1 uVar4;
  uint uVar5;
  char cVar6;
  uint uVar7;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  int local_38;
  int local_34;
  int local_30;
  undefined1 local_24 [8];
  undefined1 local_1c [4];
  uint *local_18;
  undefined1 local_14 [8];
  undefined1 local_c [8];
  
  puStack_48 = (undefined1 *)0x4a7a89;
  FUN_00405e38(local_c,PTR_LAB_004a5d10);
  puStack_48 = (undefined1 *)0x4a7a97;
  FUN_00405e38(local_14,PTR_LAB_004a5d10);
  puStack_48 = (undefined1 *)0x4a7aa5;
  FUN_00405e38(local_1c,PTR_LAB_004a5d10);
  puStack_48 = (undefined1 *)0x4a7ab3;
  FUN_00405e38(local_24,PTR_LAB_004a5d10);
  puStack_4c = &LAB_004a7d1a;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  cVar3 = *param_1;
  uVar4 = *param_2;
  puStack_48 = local_c + 8;
  FUN_004a6d68(param_1);
  FUN_004a6d68(param_2);
  FUN_004a6d6c(param_1,param_3);
  FUN_004a6d6c(param_2,local_1c);
  cVar6 = FUN_004a6730(param_1,param_2);
  if (cVar6 != '\x01') {
    local_38 = **(int **)(param_1 + 4) - **(int **)(param_2 + 4);
    if (0 < local_38) {
      do {
        FUN_004a7598(local_1c);
        local_38 = local_38 + -1;
      } while (local_38 != 0);
    }
LAB_004a7c86:
    while (cVar6 = FUN_004a6730(param_3,param_2), cVar6 != '\x01') {
      while (cVar6 = FUN_004a6730(param_3,local_1c), cVar6 != '\x01') {
        uVar5 = (*(uint **)(param_3 + 4))[1];
        if (local_18[1] == uVar5) {
          if (**(uint **)(param_3 + 4) <= *local_18) goto LAB_004a7bb3;
LAB_004a7b4e:
          uVar7 = FUN_004063fc(0x80000000,0);
          puVar1 = (uint *)(*(int *)(param_3 + 4) + (**(int **)(param_3 + 4) + -1) * 8);
          uVar5 = *puVar1;
          local_34 = FUN_00406420(uVar5 + uVar7,puVar1[1] + extraout_EDX + (uint)CARRY4(uVar5,uVar7)
                                 );
          local_30 = extraout_EDX_00;
        }
        else {
          if ((int)local_18[1] < (int)uVar5) goto LAB_004a7b4e;
LAB_004a7bb3:
          puVar2 = (undefined4 *)(*(int *)(param_3 + 4) + **(int **)(param_3 + 4) * 8);
          local_34 = FUN_00406420(*puVar2,puVar2[1]);
          local_30 = extraout_EDX_01;
        }
        if (local_30 == 0 && local_34 == 0) {
          FUN_004a6df8(param_3,local_1c);
        }
        else {
          FUN_004a6d6c(local_1c,local_24);
          FUN_004a6b7c(local_24);
          FUN_004a6df8(param_3,local_24);
          cVar6 = FUN_004a6730(param_3,local_24);
          if (cVar6 != '\x01') {
            FUN_004a6df8(param_3,local_24);
          }
        }
      }
      uVar5 = (*(uint **)(param_3 + 4))[1];
      if (local_18[1] != uVar5) goto LAB_004a7c6c;
      if (**(uint **)(param_3 + 4) <= *local_18) goto LAB_004a7c70;
    }
  }
  FUN_004a671c(local_1c);
  FUN_004a64a4(&DAT_004a7d30,local_14);
  FUN_004a64a4(&LAB_004a7d3c,local_c);
  if ((cVar3 == '\0') && (cVar6 = FUN_004a6730(param_3,local_14), cVar6 != '\x02')) {
    FUN_004a6b54(param_2,param_3,local_1c);
    FUN_004a6d6c(local_1c,param_3);
  }
  FUN_004a671c(local_c);
  FUN_004a671c(local_14);
  *param_1 = cVar3;
  *param_2 = uVar4;
  *in_FS_OFFSET = uStack_50;
  puStack_48 = &LAB_004a7d21;
  puStack_4c = (undefined1 *)0x4a7d19;
  FUN_00405f54(local_24,PTR_LAB_004a5d10,4);
  return;
LAB_004a7c6c:
  if ((int)uVar5 <= (int)local_18[1]) {
LAB_004a7c70:
    cVar6 = FUN_004a6730(local_1c,param_2);
    if (cVar6 != '\x02') {
      FUN_004a6dac(local_1c);
    }
  }
  goto LAB_004a7c86;
}

