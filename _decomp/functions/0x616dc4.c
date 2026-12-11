// rea decompile_all
// name: FUN_00616dc4
// address: 0x616dc4
// body: available
// range: 0x616dc4-0x616f86 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x616ddf (push 0x616f87 followed by fs-segment stack chaining); handler 0x616f87 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00616dc4(byte *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 uVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  uint *puVar5;
  uint uVar6;
  uint uVar7;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar8;
  undefined4 uVar9;
  undefined4 uStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined4 local_70;
  undefined1 local_6c [16];
  uint auStack_5c [16];
  uint local_1c;
  undefined1 *local_18;
  uint local_14;
  uint3 *local_10;
  byte *local_c;
  uint local_8;
  
  puStack_7c = (undefined1 *)(auStack_5c + 0x16);
  local_70 = 0;
  puStack_80 = &LAB_00616f87;
  uStack_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_84;
  iVar3 = 0;
  puVar5 = auStack_5c + 1;
  local_c = param_1;
  do {
    *puVar5 = 0xffffffff;
    iVar3 = iVar3 + 1;
    puVar5 = puVar5 + 2;
  } while (iVar3 != 8);
  uVar6 = 0;
  uVar4 = FUN_006158e0(*(undefined4 *)(param_4 + -4),4);
  if (-1 < (int)((uVar4 & 0xffff) - 1)) {
    local_14 = 0;
    local_1c = uVar4 & 0xffff;
    do {
      if ((local_14 & 0x1f) == 0) {
        uVar4 = FUN_006158e0(*(undefined4 *)(param_4 + -4),4);
        iVar3 = MulDiv(local_14,100,uVar4 & 0xffff);
        uVar9 = 0;
        FUN_0042742c(0,0,0,local_6c,0);
        puVar8 = local_6c;
        FUN_004077e0(&PTR_DAT_0060ebf8,&local_70);
        FUN_004045b4(*(undefined4 *)(*(int *)(param_4 + -4) + 4),*(undefined4 *)(param_4 + -4),1,
                     local_70,puVar8,uVar9,iVar3);
      }
      local_10 = (uint3 *)(**(code **)**(undefined4 **)(param_4 + -8))
                                    (*(undefined4 **)(param_4 + -8),local_14);
      uVar4 = FUN_006158e0(*(undefined4 *)(param_4 + -4),3);
      uVar4 = uVar4 & 0xffff;
      if (-1 < (int)(uVar4 - 1)) {
        uVar7 = uVar6;
        do {
          local_8 = (uint)*local_10;
          uVar6 = uVar7;
          do {
            if (auStack_5c[uVar6 * 2 + 1] == 0xffffffff) break;
            if (auStack_5c[uVar6 * 2] == local_8) {
              *local_c = (byte)auStack_5c[uVar6 * 2 + 1];
              goto LAB_00616f1d;
            }
            if (uVar6 == 0) {
              uVar6 = 7;
            }
            else {
              uVar6 = uVar6 - 1;
            }
          } while (uVar7 != uVar6);
          bVar2 = FUN_0061295c(*(undefined4 *)(*(int *)(param_4 + -4) + 0x20),local_8);
          *local_c = bVar2;
          uVar6 = uVar7 + 1 & 7;
          auStack_5c[uVar6 * 2] = local_8;
          auStack_5c[uVar6 * 2 + 1] = (uint)*local_c;
LAB_00616f1d:
          local_c = local_c + 1;
          local_10 = (uint3 *)((int)local_10 + 3);
          uVar4 = uVar4 - 1;
          uVar7 = uVar6;
        } while (uVar4 != 0);
      }
      local_14 = local_14 + 1;
      local_1c = local_1c - 1;
    } while (local_1c != 0);
  }
  puVar8 = puStack_7c;
  local_18 = *(undefined1 **)(*(int *)(*(int *)(param_4 + -4) + 0x20) + 4);
  for (iVar3 = *(int *)(*(int *)(*(int *)(param_4 + -4) + 0x20) + 8); 0 < iVar3; iVar3 = iVar3 + -1)
  {
    uVar1 = *local_18;
    *local_18 = local_18[2];
    local_18[2] = uVar1;
    local_18 = local_18 + 3;
  }
  *in_FS_OFFSET = uStack_84;
  puStack_7c = &LAB_00616f8e;
  puStack_80 = (undefined1 *)0x616f86;
  FUN_004052dc(&local_70,uStack_84,puVar8);
  return;
}

