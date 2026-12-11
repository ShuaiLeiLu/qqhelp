// rea decompile_all
// name: FUN_00627224
// address: 0x627224
// body: available
// range: 0x627224-0x627395 inclusive
// range: 0x62739d-0x6273a6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62724a (push 0x627396 followed by fs-segment stack chaining); handler 0x627396 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_00627224(int *param_1)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar5;
  undefined4 uStack_102c;
  undefined1 *puStack_1028;
  undefined1 *puStack_1024;
  char local_1014 [16];
  int *piStack_1004;
  int local_14;
  undefined4 local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  puVar5 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_1024 = (undefined1 *)0x62723f;
  piStack_1004 = param_1;
  local_8 = param_1;
  FUN_00626b4c(param_1);
  puStack_1028 = &LAB_00627396;
  uStack_102c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_102c;
  local_9 = 0;
  puStack_1024 = (undefined1 *)((int)register0x00000010 + -4);
  if (local_8[3] != 0) {
    if ((local_8[1] == -1) ||
       (puStack_1024 = (undefined1 *)((int)register0x00000010 + -4), (char)local_8[2] == '\0')) {
      puStack_1024 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00404cfc();
      return local_9;
    }
    do {
      while( true ) {
        local_10 = FUN_0042bac8(local_8[3]);
        iVar2 = (**(code **)(*(int *)local_8[3] + 0xc))((int *)local_8[3],local_1014,0x1000);
        if (iVar2 < 1) {
          FUN_006271dc();
          goto LAB_0062737c;
        }
        iVar3 = send(local_8[1],local_1014,iVar2,0);
        if (iVar3 == -1) {
          local_14 = WSAGetLastError();
          if (local_14 == 0x2733) {
            FUN_0042bae8(local_8[3]);
          }
          else {
            FUN_004045b4(local_8,local_8,1,&local_14);
            (**(code **)(*local_8 + 8))(local_8,local_8[1]);
            FUN_006271dc();
            if (DAT_006273a8 != (char)local_8[10]) {
              FUN_004124b4(local_8,DAT_006273a8,puVar5);
            }
          }
          goto LAB_0062737c;
        }
        if (iVar2 <= iVar3) break;
        FUN_0042bae8(local_8[3]);
      }
      iVar3 = (*(code *)**(undefined4 **)local_8[3])();
      iVar2 = extraout_EDX;
      iVar4 = FUN_0042bac8(local_8[3]);
    } while (extraout_EDX_00 != iVar2 || iVar4 != iVar3);
    FUN_006271dc(iVar2,iVar3);
LAB_0062737c:
    local_9 = 1;
  }
  puVar5 = puStack_1024;
  *in_FS_OFFSET = uStack_102c;
  puStack_1024 = (undefined1 *)0x62739d;
  puStack_1028 = (undefined1 *)0x627395;
  uVar1 = FUN_00626b58(local_8,uStack_102c,puVar5);
  return uVar1;
}

