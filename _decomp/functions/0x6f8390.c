// rea decompile_all
// name: FUN_006f8390
// address: 0x6f8390
// body: available
// range: 0x6f8390-0x6f870c inclusive
// range: 0x6f8717-0x6f871c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f83a4 (push 0x6f870d followed by fs-segment stack chaining); handler 0x6f870d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006f8390(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 fVar4;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_1c = &LAB_006f870d;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  *(undefined4 *)(param_1 + 0xd8) = 0xffc00000;
  *(undefined4 *)(param_1 + 0xdc) = 0x41dfffff;
  *(undefined4 *)(param_1 + 0xd0) = 0xffc00000;
  *(undefined4 *)(param_1 + 0xd4) = 0x41dfffff;
  *(undefined4 *)(param_1 + 0xa8) = 0;
  local_8 = -1;
  iVar2 = FUN_00406858(*(undefined4 *)(param_1 + 0xa0));
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      if (*(char *)(*(int *)(param_1 + 0xa0) + 0x18 + iVar3 * 0x68) == '\0') {
        cVar1 = *(char *)(*(int *)(param_1 + 0xa0) + 0x19 + iVar3 * 0x68);
        if (cVar1 == '\0') {
          if (*(double *)(*(int *)(param_1 + 0xa0) + 0x50 + iVar3 * 0x68) <
              *(double *)(param_1 + 0xd0)) {
            fVar4 = in_ST6;
            FUN_0040649c(*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24));
            FUN_004ad748();
            *(double *)(param_1 + 0xd0) = (double)in_ST0;
            in_ST0 = in_ST1;
            in_ST1 = in_ST2;
            in_ST2 = in_ST3;
            in_ST3 = in_ST4;
            in_ST4 = in_ST5;
            in_ST5 = in_ST6;
            in_ST6 = fVar4;
          }
        }
        else if (cVar1 == '\x01') {
          if (*(double *)(*(int *)(param_1 + 0xa0) + 0x50 + iVar3 * 0x68) <
              *(double *)(param_1 + 0xd8)) {
            *(undefined4 *)(param_1 + 0xd8) =
                 *(undefined4 *)(*(int *)(param_1 + 0xa0) + 0x50 + iVar3 * 0x68);
            *(undefined4 *)(param_1 + 0xdc) =
                 *(undefined4 *)(*(int *)(param_1 + 0xa0) + 0x54 + iVar3 * 0x68);
            *(int *)(param_1 + 0xa8) = *(int *)(param_1 + 0xa0) + iVar3 * 0x68;
          }
        }
        else if (cVar1 == '\x02') {
          if ((*(char *)(*(int *)(param_1 + 0xa0) + 0x40 + iVar3 * 0x68) == '\0') &&
             (*(char *)(*(int *)(param_1 + 0xa0) + 0x41 + iVar3 * 0x68) == '\0')) {
            cVar1 = FUN_006eded0(param_1,iVar3);
            if ((cVar1 != '\0') &&
               (*(double *)(*(int *)(param_1 + 0xa0) + 0x50 + iVar3 * 0x68) <
                *(double *)(param_1 + 0xd8))) {
              *(undefined4 *)(param_1 + 0xd8) =
                   *(undefined4 *)(*(int *)(param_1 + 0xa0) + 0x50 + iVar3 * 0x68);
              *(undefined4 *)(param_1 + 0xdc) =
                   *(undefined4 *)(*(int *)(param_1 + 0xa0) + 0x54 + iVar3 * 0x68);
              *(int *)(param_1 + 0xa8) = *(int *)(param_1 + 0xa0) + iVar3 * 0x68;
            }
          }
          else if (*(double *)(*(int *)(param_1 + 0xa0) + 0x50 + iVar3 * 0x68) <
                   *(double *)(param_1 + 0xd0)) {
            if (*(int *)(*(int *)(param_1 + 0xa0) + 0x10 + iVar3 * 0x68) <
                *(int *)(*(int *)(*(int *)(param_1 + 0xa0) + 0xc + iVar3 * 0x68) + 0x58)) {
              fVar4 = in_ST6;
              FUN_004ad774();
              *(double *)(param_1 + 0xd0) = (double)in_ST0;
              in_ST0 = in_ST1;
              in_ST1 = in_ST2;
              in_ST2 = in_ST3;
              in_ST3 = in_ST4;
              in_ST4 = in_ST5;
              in_ST5 = in_ST6;
              in_ST6 = fVar4;
              local_8 = iVar3;
            }
            else {
              fVar4 = in_ST6;
              FUN_0040649c(*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24),
                           *(int *)(param_1 + 0xa0),0x3c,0);
              FUN_004ad748();
              *(double *)(param_1 + 0xd0) = (double)in_ST0;
              in_ST0 = in_ST1;
              in_ST1 = in_ST2;
              in_ST2 = in_ST3;
              in_ST3 = in_ST4;
              in_ST4 = in_ST5;
              in_ST5 = in_ST6;
              in_ST6 = fVar4;
              local_8 = iVar3;
            }
          }
        }
        else if ((cVar1 == '\x03') &&
                (*(double *)(*(int *)(param_1 + 0xa0) + 0x50 + iVar3 * 0x68) <
                 *(double *)(param_1 + 0xd0))) {
          if (*(int *)(*(int *)(param_1 + 0xa0) + 0x10 + iVar3 * 0x68) <
              *(int *)(*(int *)(*(int *)(param_1 + 0xa0) + 0xc + iVar3 * 0x68) + 0x58)) {
            fVar4 = in_ST6;
            FUN_004ad774();
            *(double *)(param_1 + 0xd0) = (double)in_ST0;
            in_ST0 = in_ST1;
            in_ST1 = in_ST2;
            in_ST2 = in_ST3;
            in_ST3 = in_ST4;
            in_ST4 = in_ST5;
            in_ST5 = in_ST6;
            in_ST6 = fVar4;
            local_8 = iVar3;
          }
          else {
            fVar4 = in_ST6;
            FUN_0040649c(*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24),
                         *(int *)(param_1 + 0xa0),0x3c,0);
            FUN_004ad748();
            *(double *)(param_1 + 0xd0) = (double)in_ST0;
            in_ST0 = in_ST1;
            in_ST1 = in_ST2;
            in_ST2 = in_ST3;
            in_ST3 = in_ST4;
            in_ST4 = in_ST5;
            in_ST5 = in_ST6;
            in_ST6 = fVar4;
            local_8 = iVar3;
          }
        }
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  if (_DAT_006f8720 == (float10)*(double *)(param_1 + 0xd8)) {
    *(undefined4 *)(param_1 + 0xd8) = 0;
    *(undefined4 *)(param_1 + 0xdc) = 0;
    if (local_8 == -1) {
      *(undefined4 *)(param_1 + 0xa8) = *(undefined4 *)(param_1 + 0xa0);
    }
    else {
      *(int *)(param_1 + 0xa8) = *(int *)(param_1 + 0xa0) + local_8 * 0x68;
    }
  }
  *in_FS_OFFSET = uStack_20;
  return;
}

