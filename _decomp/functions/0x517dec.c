// rea decompile_all
// name: FUN_00517dec
// address: 0x517dec
// body: available
// range: 0x517dec-0x517ef7 inclusive
// range: 0x517eff-0x517f0f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x517e7a (push 0x517ef8 followed by fs-segment stack chaining); handler 0x517ef8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00517dec(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  HDC pHVar4;
  int nSavedDC;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_b0 [128];
  undefined4 uVar7;
  undefined1 *puVar8;
  int local_18;
  int local_10;
  undefined1 local_c [8];
  
  puVar8 = local_c + 8;
  local_18 = FUN_0045d814(param_1);
  if (-1 < local_18 + -1) {
    local_10 = 0;
    do {
      uVar2 = FUN_0045d7d8(param_1,local_10);
      cVar1 = FUN_00404544(uVar2,PTR_LAB_00455f20);
      if (cVar1 != '\0') {
        iVar3 = FUN_0045d7d8(param_1,local_10);
        if (*(char *)(iVar3 + 0x57) != '\0') {
          cVar1 = FUN_00460e20(iVar3);
          if (cVar1 != '\0') {
            FUN_0043b8dc(param_2);
            pHVar4 = (HDC)FUN_00436ed0();
            nSavedDC = SaveDC(pHVar4);
            uVar2 = *in_FS_OFFSET;
            *in_FS_OFFSET = auStackY_b0 + 0x88;
            uVar5 = FUN_0045d7d8(param_1,local_10);
            cVar1 = FUN_00404544(uVar5,PTR_PTR_0046fef8);
            if ((cVar1 == '\0') || (*(int *)(iVar3 + 0x30) != 0)) {
              FUN_0043b8dc(param_2);
              uVar5 = FUN_00436ed0();
              FUN_00458aec(uVar5,*(undefined4 *)(iVar3 + 0x40),*(undefined4 *)(iVar3 + 0x44));
            }
            uVar5 = *(undefined4 *)(iVar3 + 0x44);
            uVar7 = 0;
            uVar6 = FUN_0045d7d8(param_1,local_10);
            FUN_00517f10(param_2,uVar6,*(undefined4 *)(iVar3 + 0x40),uVar7,uVar5);
            *in_FS_OFFSET = uVar2;
            FUN_0043b8dc(param_2,uVar2,puVar8);
            pHVar4 = (HDC)FUN_00436ed0();
            RestoreDC(pHVar4,nSavedDC);
            return;
          }
        }
      }
      local_10 = local_10 + 1;
      local_18 = local_18 + -1;
    } while (local_18 != 0);
  }
  return;
}

