// rea decompile_all
// name: FUN_0047e9b4
// address: 0x47e9b4
// body: available
// range: 0x47e9b4-0x47ea6b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47e9d5 (push 0x47ea6c followed by fs-segment stack chaining); handler 0x47ea6c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047e9b4(int param_1,int *param_2)

{
  undefined1 *puVar1;
  char cVar2;
  LPSTR lpName;
  undefined4 uVar3;
  int iVar4;
  DWORD dwIndex;
  undefined4 *in_FS_OFFSET;
  DWORD *lpcchName;
  LPDWORD lpReserved;
  LPSTR lpClass;
  LPDWORD lpcchClass;
  PFILETIME lpftLastWriteTime;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 local_30;
  int local_2c;
  int local_28;
  undefined4 local_10;
  DWORD local_c;
  undefined4 local_8;
  
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  local_30 = 0;
  local_10 = 0;
  puStack_44 = &LAB_0047ea6c;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  local_8 = param_2;
  (**(code **)(*param_2 + 0x44))();
  cVar2 = FUN_0047e94c(param_1,&local_2c);
  if (cVar2 != '\0') {
    FUN_004053cc(&local_10,0,local_28 + 1);
    if (-1 < local_2c + -1) {
      dwIndex = 0;
      iVar4 = local_2c;
      do {
        local_c = local_28 + 1;
        lpftLastWriteTime = (PFILETIME)0x0;
        lpcchClass = (LPDWORD)0x0;
        lpClass = (LPSTR)0x0;
        lpReserved = (LPDWORD)0x0;
        lpcchName = &local_c;
        lpName = (LPSTR)FUN_0040579c(local_10);
        RegEnumKeyExA(*(HKEY *)(param_1 + 4),dwIndex,lpName,lpcchName,lpReserved,lpClass,lpcchClass,
                      lpftLastWriteTime);
        uVar3 = FUN_0040579c(local_10);
        FUN_004054d4(&local_30,uVar3);
        (**(code **)(*local_8 + 0x38))(local_8,local_30);
        dwIndex = dwIndex + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
  }
  puVar1 = puStack_40;
  *in_FS_OFFSET = uStack_48;
  puStack_40 = &LAB_0047ea73;
  puStack_44 = (undefined1 *)0x47ea63;
  FUN_004052dc(&local_30,uStack_48,puVar1);
  puStack_44 = (undefined1 *)0x47ea6b;
  FUN_004052dc(&local_10);
  return;
}

