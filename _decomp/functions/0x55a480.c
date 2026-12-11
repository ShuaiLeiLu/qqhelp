// rea decompile_all
// name: FUN_0055a480
// address: 0x55a480
// body: available
// range: 0x55a480-0x55a5d1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x55a4a3 (push 0x55a5d2 followed by fs-segment stack chaining); handler 0x55a5d2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055a480(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  undefined4 *in_FS_OFFSET;
  bool bVar7;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_1c;
  char local_15;
  uint local_14;
  uint local_10;
  undefined4 local_8;
  
  local_1c = 0;
  puStack_28 = (undefined1 *)0x55a498;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_2c = &LAB_0055a5d2;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  if (local_8 == 0) {
    local_14 = 0;
    local_10 = 0;
    puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  }
  else {
    puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040c810(local_8,&local_1c);
    FUN_00405374(&local_8,local_1c);
    iVar3 = FUN_0040559c(local_8);
    if (*(char *)(local_8 + -1 + iVar3) == 'H') {
      uVar4 = FUN_0040559c(local_8);
      FUN_0040583c(&local_8,uVar4,1);
    }
    local_14 = 0;
    local_10 = 0;
    cVar2 = FUN_0040559c(local_8);
    if (cVar2 != '\0') {
      uVar5 = 1;
      local_15 = cVar2;
      do {
        local_10 = local_10 << 4 | local_14 >> 0x1c;
        local_14 = local_14 << 4;
        uVar6 = uVar5 & 0xff;
        cVar2 = FUN_0055b480(*(undefined1 *)(local_8 + -1 + uVar6),&DAT_0055a5e8);
        if (cVar2 == '\0') {
          cVar2 = FUN_0055b480(*(undefined1 *)(local_8 + -1 + uVar6),&DAT_0055a608);
          if (cVar2 == '\0') {
            local_14 = 0;
            local_10 = 0;
            break;
          }
          uVar6 = *(byte *)(local_8 + -1 + uVar6) - 0x37;
          bVar7 = CARRY4(uVar6,local_14);
          local_14 = uVar6 + local_14;
          local_10 = ((int)uVar6 >> 0x1f) + local_10 + (uint)bVar7;
        }
        else {
          uVar6 = *(byte *)(local_8 + -1 + uVar6) - 0x30;
          bVar7 = CARRY4(uVar6,local_14);
          local_14 = uVar6 + local_14;
          local_10 = ((int)uVar6 >> 0x1f) + local_10 + (uint)bVar7;
        }
        uVar5 = uVar5 + 1;
        local_15 = local_15 + -1;
      } while (local_15 != '\0');
    }
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0055a5d9;
  puStack_2c = (undefined1 *)0x55a5c9;
  FUN_004052dc(&local_1c,uStack_30,puVar1);
  puStack_2c = (undefined1 *)0x55a5d1;
  FUN_004052dc(&local_8);
  return;
}

