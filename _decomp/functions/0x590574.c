// rea decompile_all
// name: FUN_00590574
// address: 0x590574
// body: available
// range: 0x590574-0x590649 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00590574(void)

{
  undefined2 uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int *piVar7;
  int in_stack_00000004;
  
  piVar7 = (int *)(in_stack_00000004 + -4);
  uVar2 = *(uint *)(*piVar7 + 0x30);
  uVar3 = *(uint *)(*piVar7 + 0x2c);
  uVar5 = uVar2 - uVar3;
  if (*(char *)(*piVar7 + 0x24) == '\x02') {
    iVar4 = (int)uVar3 >> 1;
    if (iVar4 < 0) {
      iVar4 = iVar4 + (uint)((uVar3 & 1) != 0);
    }
    iVar6 = (int)uVar2 >> 1;
    if (iVar6 < 0) {
      iVar6 = iVar6 + (uint)((uVar2 & 1) != 0);
    }
    if (iVar4 <= iVar6 + -1) {
      iVar6 = ((iVar6 + -1) - iVar4) + 1;
      do {
        uVar1 = *(undefined2 *)(*(int *)(*piVar7 + 0x1c) + iVar4 * 2);
        *(ushort *)(*(int *)(*piVar7 + 0x1c) + iVar4 * 2) =
             CONCAT11((char)uVar1,(char)((ushort)uVar1 >> 8));
        iVar4 = iVar4 + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
  }
  FUN_00406a34(*piVar7 + 0x1c,PTR_DAT_00586014,1,*(int *)(*piVar7 + 0x2c) + uVar5);
  FUN_00406a34(*piVar7 + 0x20,PTR_DAT_00586038,1,*(int *)(*piVar7 + 0x34) + uVar5 * 2);
  iVar4 = (int)uVar5 >> 1;
  if (iVar4 < 0) {
    iVar4 = iVar4 + (uint)((uVar5 & 1) != 0);
  }
  iVar4 = FUN_00591424(*(int *)(*piVar7 + 0x1c) + *(int *)(*piVar7 + 0x2c),
                       *(int *)(*piVar7 + 0x20) + *(int *)(*piVar7 + 0x34),iVar4,*piVar7 + 0x51);
  *(int *)(*piVar7 + 0x3c) = iVar4 + *(int *)(*piVar7 + 0x34);
  return;
}

