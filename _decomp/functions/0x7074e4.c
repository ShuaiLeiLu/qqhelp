// rea decompile_all
// name: FUN_007074e4
// address: 0x7074e4
// body: available
// range: 0x7074e4-0x707617 inclusive
// range: 0x707622-0x707627 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7074fb (push 0x707618 followed by fs-segment stack chaining); handler 0x707618 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007074e4(undefined4 param_1,int param_2)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_1c = &LAB_00707618;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if ((&DAT_0078dc1c)[param_2] == '\0') {
    cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoNCFreshExp_0070762c);
    if ((cVar1 == '\0') &&
       (cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoNCFreshExpOnly_00707650),
       cVar1 == '\0')) {
      *in_FS_OFFSET = uStack_20;
      return;
    }
    cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_FreshExp_0070767c);
    if (cVar1 == '\0') {
      if ((*(char *)(*(int *)PTR_DAT_00786710 + 0x824) == '\0') &&
         (*(char *)(DAT_0078dc08 + 0x140) == '\0')) {
        *(undefined1 *)(*(int *)PTR_DAT_00786710 + 0x824) = 1;
        cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoNCFreshExpOnly_00707650);
        if ((cVar1 == '\0') || (param_2 < 0)) {
          uVar2 = FUN_007073f0();
          *(undefined4 *)(*(int *)PTR_DAT_00786710 + 0x828) = uVar2;
        }
        else {
          *(int *)(*(int *)PTR_DAT_00786710 + 0x828) = param_2;
        }
        FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,1);
        *in_FS_OFFSET = uStack_20;
      }
      else {
        *in_FS_OFFSET = uStack_20;
      }
    }
    else {
      *in_FS_OFFSET = uStack_20;
    }
  }
  else {
    *in_FS_OFFSET = uStack_20;
  }
  return;
}

