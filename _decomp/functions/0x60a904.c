// rea decompile_all
// name: FUN_0060a904
// address: 0x60a904
// body: available
// range: 0x60a904-0x60aab0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0060a9fa) */

void FUN_0060a904(int param_1)

{
  char cVar1;
  undefined1 uVar2;
  char cVar3;
  undefined1 uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  
  cVar1 = **(char **)(param_1 + 0x40 + (uint)*(byte *)(param_1 + 0x48) * 4);
  if (cVar1 == '\x01') {
    uVar5 = *(int *)(param_1 + 0x24) + 1;
    if (uVar5 <= *(uint *)(param_1 + 0x20)) {
      iVar7 = (*(uint *)(param_1 + 0x20) - uVar5) + 1;
      do {
        iVar6 = *(int *)(param_1 + 0x40 + (uint)*(byte *)(param_1 + 0x48) * 4);
        *(char *)(iVar6 + uVar5) =
             *(char *)(*(int *)(param_1 + 0x40 + (uint)*(byte *)(param_1 + 0x48) * 4) +
                      (uVar5 - *(int *)(param_1 + 0x24))) + *(char *)(iVar6 + uVar5);
        uVar5 = uVar5 + 1;
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
  }
  else if (cVar1 == '\x02') {
    iVar7 = *(int *)(param_1 + 0x20);
    if (iVar7 != 0) {
      iVar6 = 1;
      do {
        *(char *)(*(int *)(param_1 + 0x40 + (uint)*(byte *)(param_1 + 0x48) * 4) + iVar6) =
             *(char *)(*(int *)(param_1 + 0x40 + ((*(byte *)(param_1 + 0x48) ^ 1) & 0x7f) * 4) +
                      iVar6) +
             *(char *)(*(int *)(param_1 + 0x40 + (*(byte *)(param_1 + 0x48) & 0x7f) * 4) + iVar6);
        iVar6 = iVar6 + 1;
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
  }
  else if (cVar1 == '\x03') {
    iVar7 = *(int *)(param_1 + 0x20);
    if (iVar7 != 0) {
      iVar6 = 1;
      do {
        if (iVar6 - 1U < *(uint *)(param_1 + 0x24)) {
          uVar5 = 0;
        }
        else {
          uVar5 = (uint)*(byte *)(*(int *)(param_1 + 0x40 + (uint)*(byte *)(param_1 + 0x48) * 4) +
                                 (iVar6 - *(uint *)(param_1 + 0x24)));
        }
        *(char *)(*(int *)(param_1 + 0x40 + (uint)*(byte *)(param_1 + 0x48) * 4) + iVar6) =
             (char)((int)(*(byte *)(*(int *)(param_1 + 0x40 +
                                            ((*(byte *)(param_1 + 0x48) ^ 1) & 0x7f) * 4) + iVar6) +
                         uVar5) >> 1) +
             *(char *)(*(int *)(param_1 + 0x40 + (uint)*(byte *)(param_1 + 0x48) * 4) + iVar6);
        iVar6 = iVar6 + 1;
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
  }
  else if (cVar1 == '\x04') {
    uVar4 = 0;
    uVar2 = 0;
    iVar7 = *(int *)(param_1 + 0x20);
    if (iVar7 != 0) {
      iVar6 = 1;
      do {
        if (*(uint *)(param_1 + 0x24) <= iVar6 - 1U) {
          uVar4 = *(undefined1 *)
                   (*(int *)(param_1 + 0x40 + (uint)*(byte *)(param_1 + 0x48) * 4) +
                   (iVar6 - *(int *)(param_1 + 0x24)));
          uVar2 = *(undefined1 *)
                   (*(int *)(param_1 + 0x40 + ((*(byte *)(param_1 + 0x48) ^ 1) & 0x7f) * 4) +
                   (iVar6 - *(int *)(param_1 + 0x24)));
        }
        cVar1 = *(char *)(*(int *)(param_1 + 0x40 + (uint)*(byte *)(param_1 + 0x48) * 4) + iVar6);
        cVar3 = FUN_006082ec(uVar4,*(undefined1 *)
                                    (*(int *)(param_1 + 0x40 +
                                             ((*(byte *)(param_1 + 0x48) ^ 1) & 0x7f) * 4) + iVar6),
                             uVar2);
        *(char *)(*(int *)(param_1 + 0x40 + (uint)*(byte *)(param_1 + 0x48) * 4) + iVar6) =
             cVar3 + cVar1;
        iVar6 = iVar6 + 1;
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
  }
  return;
}

