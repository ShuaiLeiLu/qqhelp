// rea decompile_all
// name: FUN_0041017c
// address: 0x41017c
// body: available
// range: 0x41017c-0x4102cc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4101a1 (push 0x4102cd followed by fs-segment stack chaining); handler 0x4102cd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041017c(int param_1,undefined4 *param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  LPCSTR lpFormat;
  LCID Locale;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  DWORD dwFlags;
  SYSTEMTIME *lpDate;
  CHAR *lpDateStr;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uStack_134;
  undefined1 *puStack_130;
  undefined1 *puStack_12c;
  undefined4 local_120;
  CHAR local_11c [256];
  SYSTEMTIME local_1c;
  CHAR *local_c;
  undefined4 local_8;
  
  puStack_12c = local_11c + 0x118;
  local_120 = 0;
  local_8 = 0;
  puStack_130 = &LAB_004102cd;
  uStack_134 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_134;
  FUN_004052dc(param_2);
  local_1c.wYear = *(WORD *)(param_4 + -0xe);
  local_1c.wMonth = *(WORD *)(param_4 + -0x10);
  local_1c.wDay = *(WORD *)(param_4 + -0x12);
  FUN_00405374(&local_8,&DAT_004102e4);
  iVar3 = 0x100;
  lpDateStr = local_11c;
  lpFormat = (LPCSTR)FUN_0040579c(local_8);
  lpDate = &local_1c;
  dwFlags = 4;
  Locale = GetThreadLocale();
  iVar3 = GetDateFormatA(Locale,dwFlags,lpDate,lpFormat,lpDateStr,iVar3);
  if (iVar3 != 0) {
    FUN_0040554c(param_2,local_11c,0x100);
    if (param_1 == 1) {
      if (DAT_0078a96c == 4) {
        if (DAT_0078a970 == 1) {
          uVar2 = FUN_0040559c(*param_2);
          iVar3 = FUN_00412f28(*param_2,uVar2);
          if (iVar3 == 4) {
            iVar3 = FUN_0041303c(*param_2,3);
            local_c = local_11c + iVar3 + -1;
            FUN_004054d4(&local_120,local_c);
            uVar2 = FUN_004130a0(local_120,2);
            FUN_004053cc(param_2,local_c,uVar2);
          }
        }
      }
      else if (DAT_0078a96c == 0x11) {
        puVar4 = param_2;
        uVar2 = FUN_004130a0(*param_2,1);
        FUN_004057fc(*param_2,1,uVar2,puVar4);
      }
    }
  }
  puVar1 = puStack_12c;
  *in_FS_OFFSET = uStack_134;
  puStack_12c = &LAB_004102d4;
  puStack_130 = (undefined1 *)0x4102c4;
  FUN_004052dc(&local_120,uStack_134,puVar1);
  puStack_130 = (undefined1 *)0x4102cc;
  FUN_004052dc(&local_8);
  return;
}

