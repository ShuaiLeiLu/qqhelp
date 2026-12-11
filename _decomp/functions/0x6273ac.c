// rea decompile_all
// name: FUN_006273ac
// address: 0x6273ac
// body: available
// range: 0x6273ac-0x6274b0 inclusive
// range: 0x6274b8-0x6274cd inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6273cb (push 0x6274ce followed by fs-segment stack chaining); handler 0x6274ce lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6273e1 (push 0x6274b1 followed by fs-segment stack chaining); handler 0x6274b1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006273ac(int *param_1,char *param_2,int param_3)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_2c;
  undefined4 local_28;
  undefined1 local_24;
  int local_20;
  undefined1 local_1c;
  undefined1 *local_18;
  undefined1 local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = 0;
  puStack_3c = &LAB_006274ce;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_44 = (undefined1 *)0x6273d6;
  local_8 = param_1;
  FUN_00626b4c(param_1);
  puStack_48 = &LAB_006274b1;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  local_c = 0;
  if ((char)local_8[2] == '\0') {
    puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00404cfc();
    puVar1 = puStack_38;
    *in_FS_OFFSET = uStack_40;
    puStack_38 = &LAB_006274d5;
    puStack_3c = (undefined1 *)0x6274cd;
    FUN_004052dc(&local_2c,uStack_40,puVar1);
    return;
  }
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = send(local_8[1],param_2,param_3,0);
  if (local_c == -1) {
    local_10 = WSAGetLastError();
    if (local_10 != 0x2733) {
      FUN_004045b4(local_8,local_8,1,&local_10);
      (**(code **)(*local_8 + 8))(local_8,local_8[1]);
      if (local_10 != 0) {
        FUN_00411c98(local_10,&local_2c);
        local_28 = local_2c;
        local_24 = 0xb;
        local_20 = local_10;
        local_1c = 0;
        local_18 = &LAB_006274e8;
        local_14 = 0xb;
        FUN_004125d8(PTR_DAT_00625e54,1,PTR_PTR_00787344,2,&local_28);
        FUN_00404c50();
      }
    }
  }
  puVar1 = puStack_44;
  *in_FS_OFFSET = uStack_4c;
  puStack_44 = (undefined1 *)0x6274b8;
  puStack_48 = (undefined1 *)0x6274b0;
  FUN_00626b58(local_8,uStack_4c,puVar1);
  return;
}

