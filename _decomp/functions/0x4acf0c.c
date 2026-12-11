// rea decompile_all
// name: FUN_004acf0c
// address: 0x4acf0c
// body: available
// range: 0x4acf0c-0x4ad00d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4acf28 (push 0x4ad00e followed by fs-segment stack chaining); handler 0x4ad00e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing reports a terminal call at 0x4acfef to 0x407e60 KERNEL32.DLL::ExitProcess (external=false, thunk=true, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004acf0c(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_20 = &LAB_004ad00e;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_8 = param_1;
  iVar2 = (**(code **)(**(int **)(param_1 + 0x21c) + 0x14))();
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      (**(code **)(**(int **)(local_8 + 0x21c) + 0xc))(*(int **)(local_8 + 0x21c),iVar4,&local_c);
      iVar3 = FUN_004ad070(local_c);
      if (iVar3 != 200) {
        *(undefined1 *)(local_8 + 0x236) = 1;
        break;
      }
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  if (*(char *)(local_8 + 0x236) != '\0') {
    iVar2 = (**(code **)(**(int **)(local_8 + 0x220) + 0x14))();
    if (-1 < iVar2 + -1) {
      iVar4 = 0;
      do {
        (**(code **)(**(int **)(local_8 + 0x220) + 0xc))(*(int **)(local_8 + 0x220),iVar4,&local_c);
        iVar3 = FUN_004ad070(local_c);
        if (iVar3 != 200) {
          FUN_0047aa84(*(undefined4 *)PTR_DAT_007870d0,&LAB_004ad024,&DAT_004ad01c,0x40010);
          ShellExecuteA((HWND)0x0,&DAT_004ad068,s_http___www_qqhelper_net__updatef_004ad044,
                        (LPCSTR)0x0,(LPCSTR)0x0,0);
                    /* WARNING: Subroutine does not return */
          ExitProcess(0);
        }
        iVar4 = iVar4 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_004ad015;
  puStack_20 = (undefined1 *)0x4ad00d;
  FUN_004052dc(&local_c,uStack_24,puVar1);
  return;
}

