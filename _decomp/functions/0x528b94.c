// rea decompile_all
// name: FUN_00528b94
// address: 0x528b94
// body: available
// range: 0x528b94-0x528d71 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x528bc0 (push 0x528d72 followed by fs-segment stack chaining); handler 0x528d72 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00528b94(int param_1,int param_2,undefined4 *param_3,int param_4,int param_5,int *param_6)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  byte bVar5;
  undefined1 *apuStackY_1828 [1520];
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined4 local_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 local_38;
  int local_34;
  int local_30;
  undefined4 local_2c;
  int aiStack_28 [6];
  int local_10;
  int local_c;
  undefined1 auStack_8 [4];
  
  bVar5 = 0;
  puStack_5c = auStack_8 + 4;
  local_38 = 0;
  aiStack_28[3] = 0;
  local_4c = *param_3;
  uStack_48 = param_3[1];
  uStack_44 = param_3[2];
  uStack_40 = param_3[3];
  puStack_60 = &LAB_00528d72;
  uStack_64 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_64;
  aiStack_28[5] = param_5;
  puVar1 = auStack_8 + 4;
  if (param_5 != 0) {
    cVar2 = FUN_005606e4(param_5,param_1);
    puVar1 = puStack_5c;
    if (cVar2 != '\0') {
      local_30 = *(int *)(*(int *)(aiStack_28[5] + 0x7894) + param_1 * 300 + 0x40 + param_2 * 0x38);
      if (local_30 == 100) {
        iVar3 = (**(code **)(*param_6 + 0x2c))();
        iVar4 = FUN_0055aa54(&local_4c,0);
        puVar1 = puStack_5c;
        if (iVar3 == iVar4) {
          iVar3 = (**(code **)(*param_6 + 0x20))();
          iVar4 = FUN_0055aa68(&local_4c,0);
          puVar1 = puStack_5c;
          if (iVar3 == iVar4) {
            FUN_005239c8(param_6,&local_4c,0,0);
            puVar1 = puStack_5c;
          }
        }
      }
      else {
        local_2c = local_4c;
        *(undefined1 **)(auStack_8 + (uint)bVar5 * -8 + -0x20) =
             apuStackY_1828[(uint)bVar5 * -2 + 0x5f8];
        *(undefined1 **)(auStack_8 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + -0x1c) =
             apuStackY_1828[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9];
        *(undefined1 **)
         ((int)(auStack_8 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + -0x1c) +
         ((uint)bVar5 * -2 + 1) * 4) =
             (apuStackY_1828 + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9)[(uint)bVar5 * -2 + 1];
        aiStack_28[4] = 0xffffffff;
        if (param_4 == 0xff00ff) {
          local_34 = *(int *)(*(int *)(aiStack_28[5] + 0x7894) + param_1 * 300 + 0xc +
                             param_2 * 0x38);
          local_c = *(int *)(*(int *)(aiStack_28[5] + 0x7894) + param_1 * 300 + 0x30 +
                            param_2 * 0x38);
          local_10 = *(int *)(*(int *)(aiStack_28[5] + 0x7894) + param_1 * 300 + 0x24 +
                             param_2 * 0x38);
          if (0 < local_10) {
            FUN_00405374(&local_38,
                         *(undefined4 *)
                          (*(int *)(aiStack_28[5] + 0x7894) + param_1 * 300 + 0x28 + param_2 * 0x38)
                        );
            FUN_00406b9c(aiStack_28 + 3,
                         *(undefined4 *)
                          (*(int *)(aiStack_28[5] + 0x7894) + param_1 * 300 + 0x2c + param_2 * 0x38)
                         ,PTR_DAT_004ae694);
          }
          if (0 < local_c) {
            aiStack_28[4] =
                 *(undefined4 *)
                  (*(int *)(aiStack_28[5] + 0x7894) + param_1 * 300 + 0x34 + param_2 * 0x38);
          }
        }
        else {
          local_c = 0;
          local_10 = 0;
          local_34 = param_4;
          local_30 = 0;
        }
        FUN_0052861c(&param_6);
        puVar1 = puStack_5c;
      }
    }
  }
  puStack_5c = puVar1;
  puVar1 = puStack_5c;
  *in_FS_OFFSET = uStack_64;
  puStack_5c = &LAB_00528d79;
  puStack_60 = (undefined1 *)0x528d63;
  FUN_004052dc(&local_38,uStack_64,puVar1);
  puStack_60 = (undefined1 *)0x528d71;
  FUN_00406b60(aiStack_28 + 3,PTR_DAT_004ae694);
  return;
}

