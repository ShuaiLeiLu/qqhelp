// rea decompile_all
// name: FUN_004f2e3c
// address: 0x4f2e3c
// body: available
// range: 0x4f2e3c-0x4f3172 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f2e3c(int param_1,int *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined4 uVar7;
  int iVar8;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  undefined1 local_3c [16];
  int local_2c;
  float10 local_28;
  int local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  FUN_00406b60(param_2,PTR_DAT_004d508c);
  FUN_004f2b28(param_1,&local_4c);
  FUN_004f2e08(param_1,local_3c);
  iVar4 = FUN_004f3354(param_1);
  FUN_00406a34(param_2,PTR_DAT_004d508c,1,iVar4);
  cVar3 = FUN_004f3174(param_1);
  if (cVar3 == '\x01') {
    cVar3 = FUN_004f2298(param_1);
    if (cVar3 == '\0') {
      iVar5 = FUN_0055aa54(&local_4c,0);
      local_2c = FUN_0055aa54(local_3c,0);
      local_2c = iVar5 - local_2c;
      local_28 = (float10)local_2c;
      local_1c = FUN_004f3354(param_1);
      local_1c = local_1c + -1;
      *(double *)(param_1 + 0x88) = (double)(local_28 / (float10)local_1c);
      uVar6 = FUN_0055aa54(local_3c,0);
      iVar5 = (int)uVar6 >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((uVar6 & 1) != 0);
      }
      if (-1 < iVar4 + -1) {
        iVar8 = 0;
        do {
          local_2c = iVar8;
          uVar7 = FUN_004034f4();
          FUN_00407b80(uVar7,0,&local_18,iVar5);
          iVar1 = *param_2;
          *(undefined4 *)(iVar1 + iVar8 * 8) = local_18;
          *(undefined4 *)(iVar1 + 4 + iVar8 * 8) = local_14;
          iVar8 = iVar8 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
    }
    else {
      iVar5 = FUN_0055aa68(&local_4c,0);
      local_2c = FUN_0055aa68(local_3c,0);
      local_2c = iVar5 - local_2c;
      local_28 = (float10)local_2c;
      local_1c = FUN_004f3354(param_1);
      local_1c = local_1c + -1;
      *(double *)(param_1 + 0x88) = (double)(local_28 / (float10)local_1c);
      uVar6 = FUN_0055aa68(local_3c,0);
      iVar5 = (int)uVar6 >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((uVar6 & 1) != 0);
      }
      if (-1 < iVar4 + -1) {
        iVar8 = 0;
        do {
          local_2c = iVar8;
          uVar7 = FUN_004034f4();
          FUN_00407b80(0,uVar7,&local_18,iVar5);
          iVar1 = *param_2;
          *(undefined4 *)(iVar1 + iVar8 * 8) = local_18;
          *(undefined4 *)(iVar1 + 4 + iVar8 * 8) = local_14;
          iVar8 = iVar8 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
    }
  }
  else {
    cVar3 = FUN_004f2298(param_1);
    if (cVar3 == '\0') {
      uVar6 = FUN_0055aa54(local_3c,0);
      iVar5 = (int)uVar6 >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((uVar6 & 1) != 0);
      }
      FUN_00407b80(iVar5 + local_4c,0,&local_18);
      puVar2 = (undefined4 *)*param_2;
      *puVar2 = local_18;
      puVar2[1] = local_14;
      if (-1 < iVar4 + -3) {
        iVar8 = iVar4 + -2;
        iVar5 = 0;
        do {
          uVar7 = FUN_004f3368(param_1,iVar5);
          FUN_00407b80(uVar7,0,&local_18);
          iVar1 = *param_2;
          *(undefined4 *)(iVar1 + 8 + iVar5 * 8) = local_18;
          *(undefined4 *)(iVar1 + 0xc + iVar5 * 8) = local_14;
          iVar5 = iVar5 + 1;
          iVar8 = iVar8 + -1;
        } while (iVar8 != 0);
      }
      uVar6 = FUN_0055aa54(local_3c,0);
      iVar5 = (int)uVar6 >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((uVar6 & 1) != 0);
      }
      FUN_00407b80(local_44 - iVar5,0,&local_18);
      iVar5 = *param_2;
      *(undefined4 *)(iVar5 + -8 + iVar4 * 8) = local_18;
      *(undefined4 *)(iVar5 + -4 + iVar4 * 8) = local_14;
    }
    else {
      uVar6 = FUN_0055aa68(local_3c,0);
      iVar5 = (int)uVar6 >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((uVar6 & 1) != 0);
      }
      FUN_00407b80(0,iVar5 + local_48,&local_18);
      puVar2 = (undefined4 *)*param_2;
      *puVar2 = local_18;
      puVar2[1] = local_14;
      if (-1 < iVar4 + -3) {
        iVar8 = iVar4 + -2;
        iVar5 = 0;
        do {
          uVar7 = FUN_004f3368(param_1,iVar5);
          FUN_00407b80(0,uVar7,&local_18);
          iVar1 = *param_2;
          *(undefined4 *)(iVar1 + 8 + iVar5 * 8) = local_18;
          *(undefined4 *)(iVar1 + 0xc + iVar5 * 8) = local_14;
          iVar5 = iVar5 + 1;
          iVar8 = iVar8 + -1;
        } while (iVar8 != 0);
      }
      uVar6 = FUN_0055aa68(local_3c,0);
      iVar5 = (int)uVar6 >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((uVar6 & 1) != 0);
      }
      FUN_00407b80(0,local_40 - iVar5,&local_18);
      iVar5 = *param_2;
      *(undefined4 *)(iVar5 + -8 + iVar4 * 8) = local_18;
      *(undefined4 *)(iVar5 + -4 + iVar4 * 8) = local_14;
    }
  }
  return;
}

