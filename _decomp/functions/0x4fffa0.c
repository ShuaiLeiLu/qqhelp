// rea decompile_all
// name: FUN_004fffa0
// address: 0x4fffa0
// body: available
// range: 0x4fffa0-0x500171 inclusive
// range: 0x500179-0x500189 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x500072 (push 0x500172 followed by fs-segment stack chaining); handler 0x500172 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004fffa0(int param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  HDC pHVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  ushort uVar8;
  ushort uVar9;
  undefined4 *in_FS_OFFSET;
  int left;
  int top;
  undefined4 uVar10;
  undefined1 *puVar11;
  undefined4 local_38;
  int local_34;
  undefined1 local_30 [8];
  int local_28;
  int local_24;
  int local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puVar11 = local_30 + 0x2c;
  local_c = param_2;
  local_8 = param_1;
  FUN_00459b50(param_1,&local_28);
  local_18 = FUN_0045d814(*(undefined4 *)(local_8 + 0x30));
  if (-1 < local_18 + -1) {
    local_10 = 0;
    do {
      iVar2 = FUN_0045d7d8(*(undefined4 *)(local_8 + 0x30),local_10);
      if (iVar2 != local_8) {
        iVar2 = FUN_0045d7d8(*(undefined4 *)(local_8 + 0x30),local_10);
        if (*(char *)(iVar2 + 0x57) != '\0') {
          iVar2 = FUN_0045d7d8(*(undefined4 *)(local_8 + 0x30),local_10);
          if ((*(byte *)(iVar2 + 0x50) & 0x40) != 0) {
            uVar3 = FUN_0045d7d8(*(undefined4 *)(local_8 + 0x30),local_10);
            FUN_00459b50(uVar3,&local_38);
            cVar1 = FUN_00407b88(&local_28,&local_38);
            if (cVar1 != '\0') {
LAB_00500056:
              pHVar4 = (HDC)FUN_00436ed0(local_c);
              local_14 = SaveDC(pHVar4);
              uVar3 = *in_FS_OFFSET;
              *in_FS_OFFSET = local_30 + -0x18;
              FUN_004369bc(local_c);
              iVar2 = FUN_0045d7d8(*(undefined4 *)(local_8 + 0x30),local_10);
              uVar8 = *(ushort *)(iVar2 + 0x54) | DAT_0050018c;
              iVar2 = FUN_0045d7d8(*(undefined4 *)(local_8 + 0x30),local_10);
              *(ushort *)(iVar2 + 0x54) = uVar8;
              uVar5 = FUN_00436ed0(local_c);
              FUN_00458aec(uVar5,local_38 - local_28,local_34 - local_24);
              iVar2 = FUN_0045d7d8(*(undefined4 *)(local_8 + 0x30),local_10);
              iVar2 = *(int *)(iVar2 + 0x4c);
              iVar6 = FUN_0045d7d8(*(undefined4 *)(local_8 + 0x30),local_10);
              iVar6 = *(int *)(iVar6 + 0x48);
              top = 0;
              left = 0;
              pHVar4 = (HDC)FUN_00436ed0(local_c);
              IntersectClipRect(pHVar4,left,top,iVar6,iVar2);
              uVar10 = 0;
              uVar5 = FUN_0045d7d8(*(undefined4 *)(local_8 + 0x30),local_10);
              uVar7 = FUN_00436ed0(local_c);
              FUN_0045b388(uVar5,0xf,uVar7,uVar10);
              iVar2 = FUN_0045d7d8(*(undefined4 *)(local_8 + 0x30),local_10);
              uVar9 = ~DAT_0050018c;
              uVar8 = *(ushort *)(iVar2 + 0x54);
              iVar2 = FUN_0045d7d8(*(undefined4 *)(local_8 + 0x30),local_10);
              *(ushort *)(iVar2 + 0x54) = uVar9 & uVar8;
              FUN_00436da4(local_c);
              *in_FS_OFFSET = uVar3;
              iVar2 = local_14;
              pHVar4 = (HDC)FUN_00436ed0(local_c,uVar3,puVar11);
              RestoreDC(pHVar4,iVar2);
              return;
            }
            cVar1 = FUN_00407b88(&local_28,local_30);
            if (cVar1 != '\0') goto LAB_00500056;
          }
        }
      }
      local_10 = local_10 + 1;
      local_18 = local_18 + -1;
    } while (local_18 != 0);
  }
  return;
}

