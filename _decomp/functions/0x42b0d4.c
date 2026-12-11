// rea decompile_all
// name: FUN_0042b0d4
// address: 0x42b0d4
// body: available
// range: 0x42b0d4-0x42b210 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42b0f4 (push 0x42b22e followed by fs-segment stack chaining); handler 0x42b22e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42b10a (push 0x42b211 followed by fs-segment stack chaining); handler 0x42b211 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042b0d4(int *param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  byte bVar2;
  byte bVar3;
  undefined4 uVar4;
  LPSTR pCVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_14;
  byte *local_10;
  byte *local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  puStack_24 = &LAB_0042b22e;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_2c = (undefined1 *)0x42b0ff;
  local_8 = param_1;
  FUN_0042a12c(param_1);
  puStack_30 = &LAB_0042b211;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_8 + 0x44))();
  for (local_c = (byte *)FUN_0040579c(param_2); (byte)(*local_c - 1) < 0x20;
      local_c = (byte *)CharNextA((LPCSTR)local_c)) {
  }
  while (puVar1 = puStack_2c, *local_c != 0) {
    bVar2 = FUN_0042b254(local_8);
    if (bVar2 == *local_c) {
      uVar4 = FUN_0042b254(local_8);
      FUN_0040cd3c(&local_c,uVar4,&local_14);
    }
    else {
      local_10 = local_c;
      for (; (bVar2 = *local_c, 0x20 < bVar2 && (bVar3 = FUN_0042b23c(local_8), bVar2 != bVar3));
          local_c = (byte *)CharNextA((LPCSTR)local_c)) {
      }
      FUN_004053cc(&local_14,local_10,(int)local_c - (int)local_10);
    }
    (**(code **)(*local_8 + 0x38))(local_8,local_14);
    for (; (byte)(*local_c - 1) < 0x20; local_c = (byte *)CharNextA((LPCSTR)local_c)) {
    }
    bVar2 = FUN_0042b23c(local_8);
    if (bVar2 == *local_c) {
      local_10 = local_c;
      pCVar5 = CharNextA((LPCSTR)local_c);
      if (*pCVar5 == '\0') {
        (**(code **)(*local_8 + 0x38))(local_8,0);
      }
      do {
        local_c = (byte *)CharNextA((LPCSTR)local_c);
      } while ((byte)(*local_c - 1) < 0x20);
    }
  }
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_0042b218;
  puStack_30 = (undefined1 *)0x42b210;
  FUN_0042a1e8(local_8,uStack_34,puVar1);
  return;
}

