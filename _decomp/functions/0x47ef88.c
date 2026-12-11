// rea decompile_all
// name: FUN_0047ef88
// address: 0x47ef88
// body: available
// range: 0x47ef88-0x47f034 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47efa3 (push 0x47f035 followed by fs-segment stack chaining); handler 0x47f035 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047ef88(void)

{
  undefined1 *puVar1;
  char *pcVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  undefined4 uStack_1f4;
  undefined1 *puStack_1f0;
  undefined1 *puStack_1ec;
  WSADATA local_1e0;
  char local_50 [64];
  int local_10;
  char **local_c;
  undefined4 local_8;
  
  puStack_1ec = local_50 + 0x4c;
  local_10 = 0;
  puStack_1f0 = &LAB_0047f035;
  uStack_1f4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1f4;
  WSAStartup(0x101,&local_1e0);
  gethostname(local_50,0x40);
  local_8 = gethostbyname(local_50);
  if (local_8 != (hostent *)0x0) {
    local_c = local_8->h_addr_list;
    for (iVar3 = 0; (_union_1226 *)local_c[iVar3] != (_union_1226 *)0x0; iVar3 = iVar3 + 1) {
      pcVar2 = inet_ntoa((in_addr)((_union_1226 *)local_c[iVar3])->S_un_b);
      FUN_004054d4(&local_10,pcVar2);
    }
    WSACleanup();
    bVar4 = local_10 == 0;
    if ((bVar4) || (FUN_004056e8(local_10,s_127_0_0_1_0047f04c), bVar4)) {
    }
  }
  puVar1 = puStack_1ec;
  *in_FS_OFFSET = uStack_1f4;
  puStack_1ec = &LAB_0047f03c;
  puStack_1f0 = (undefined1 *)0x47f034;
  FUN_004052dc(&local_10,uStack_1f4,puVar1);
  return;
}

