// rea decompile_all
// name: FUN_006f0c48
// address: 0x6f0c48
// body: available
// range: 0x6f0c48-0x6f0e40 inclusive
// range: 0x6f0e4b-0x6f0e75 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f0c6c (push 0x6f0e76 followed by fs-segment stack chaining); handler 0x6f0e76 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f0c7a (push 0x6f0e41 followed by fs-segment stack chaining); handler 0x6f0e41 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006f0c48(int param_1)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  double local_2c;
  double local_24;
  double local_1c;
  double local_14;
  undefined8 local_c;
  
  puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_58 = (undefined1 *)((int)register0x00000010 + -4);
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  puStack_50 = &LAB_006f0e76;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puStack_5c = &LAB_006f0e41;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(int *)(param_1 + 0xb4) != 0) {
    cVar3 = (**(code **)(**(int **)(param_1 + 0xb4) + 0x2c))
                      (*(int **)(param_1 + 0xb4),&DAT_006f0e88);
    if (cVar3 == '\0') {
      *(undefined1 *)(param_1 + 0x11c) = 0;
      puVar1 = puStack_58;
      puVar2 = puStack_4c;
    }
    else {
      (**(code **)(**(int **)(param_1 + 0xb4) + 0x34))
                (*(int **)(param_1 + 0xb4),u_beginTime_006f0e94);
      FUN_006cdb5c(PTR_DAT_006cc700);
      local_c = (double)in_ST0;
      (**(code **)(**(int **)(param_1 + 0xb4) + 0x34))(*(int **)(param_1 + 0xb4),u_endTime_006f0eac)
      ;
      FUN_006cdb5c(PTR_DAT_006cc700);
      local_14 = (double)in_ST1;
      (**(code **)(**(int **)(param_1 + 0xb4) + 0x4c))
                (*(int **)(param_1 + 0xb4),u_time_006f0ec0,&local_34);
      FUN_00405564(&local_30,local_34);
      FUN_00416bcc(local_30,2,&local_38);
      uVar4 = FUN_0040d250(local_38,0);
      FUN_00416c3c(local_30,2,&local_3c);
      uVar5 = FUN_0040d250(local_3c,0);
      FUN_006cee98(PTR_DAT_006cc754);
      local_2c = (double)in_ST2;
      if (local_c <= local_2c) {
        if (local_2c <= local_14) {
          uVar10 = 0;
          uVar9 = 0;
          uVar6 = FUN_004ad448();
          uVar7 = FUN_004ad424();
          uVar8 = FUN_004ad400();
          FUN_004ad7cc(uVar8,uVar7,uVar6,uVar9,uVar10,uVar5,uVar4);
          local_1c = (double)in_ST3;
          FUN_004ad71c();
          local_24 = (double)in_ST4;
          if ((local_2c < local_1c) || (local_24 < local_2c)) {
            *(undefined1 *)(param_1 + 0x11c) = 0;
          }
          else {
            *(undefined1 *)(param_1 + 0x11c) = 1;
          }
          puVar1 = puStack_58;
          puVar2 = puStack_4c;
          if (*(char *)(param_1 + 0x11c) == '\0') {
            FUN_004ad700(0xffffffff);
            local_1c = (double)in_ST5;
            FUN_004ad71c();
            local_24 = (double)in_ST6;
            puVar1 = puStack_58;
            puVar2 = puStack_4c;
            if ((local_2c < local_1c) || (local_24 < local_2c)) {
              *(undefined1 *)(param_1 + 0x11c) = 0;
            }
            else {
              *(undefined1 *)(param_1 + 0x11c) = 1;
            }
          }
          goto LAB_006f0e37;
        }
      }
      *(undefined1 *)(param_1 + 0x11c) = 0;
      puVar1 = puStack_58;
      puVar2 = puStack_4c;
    }
  }
LAB_006f0e37:
  puStack_4c = puVar2;
  puStack_58 = puVar1;
  puVar1 = puStack_4c;
  *in_FS_OFFSET = uStack_60;
  *in_FS_OFFSET = uStack_54;
  puStack_4c = &LAB_006f0e7d;
  puStack_50 = (undefined1 *)0x6f0e65;
  FUN_00405300(&local_3c,2,puVar1);
  puStack_50 = (undefined1 *)0x6f0e6d;
  FUN_004059e8(&local_34);
  puStack_50 = (undefined1 *)0x6f0e75;
  FUN_004052dc(&local_30);
  return;
}

