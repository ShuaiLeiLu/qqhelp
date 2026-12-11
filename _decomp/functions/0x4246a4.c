// rea decompile_all
// name: FUN_004246a4
// address: 0x4246a4
// body: available
// range: 0x4246a4-0x424713 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004246a4(int param_1,undefined1 *param_2)

{
  int iVar1;
  int iVar2;
  undefined1 uVar3;
  byte bVar5;
  undefined1 *puVar4;
  undefined2 uVar6;
  uint uVar7;
  undefined1 *puVar8;
  int iVar9;
  uint uVar10;
  
  if (param_1 != 0) {
    puVar4 = param_2;
    if (param_2 != (undefined1 *)0x0) {
      puVar4 = (undefined1 *)(CONCAT11(*param_2,param_2[-4]) & 0xdfff);
    }
    while( true ) {
      iVar1 = param_1 + 2 + (uint)*(byte *)(param_1 + 1);
      uVar7 = (uint)*(byte *)(iVar1 + 10);
      uVar10 = (uint)*(ushort *)(iVar1 + 0xb + uVar7);
      if (uVar10 != 0) {
        iVar2 = iVar1 + 0xd + uVar7;
        do {
          puVar8 = (undefined1 *)
                   (CONCAT22((short)(uVar7 >> 0x10),*(undefined2 *)(iVar2 + 0x1a)) & 0xffffdfff);
          if (puVar8 == puVar4) {
            iVar9 = CONCAT22((short)((uint)puVar8 >> 0x10),(ushort)(byte)puVar8);
            while( true ) {
              uVar6 = (undefined2)((uint)puVar4 >> 0x10);
              uVar3 = SUB41(puVar4,0);
              bVar5 = param_2[iVar9 + -1] ^ *(byte *)(iVar2 + 0x1a + iVar9);
              puVar4 = (undefined1 *)CONCAT22(uVar6,CONCAT11(bVar5,uVar3));
              if ((bVar5 & 0xdf) != 0) break;
              iVar9 = iVar9 + -1;
              if (iVar9 == 0) {
                return;
              }
            }
            puVar4 = (undefined1 *)(CONCAT22(uVar6,CONCAT11(*param_2,uVar3)) & 0xffffdfff);
            puVar8 = (undefined1 *)CONCAT31((int3)((uint)iVar9 >> 8),*(undefined1 *)(iVar2 + 0x1a));
          }
          uVar7 = CONCAT22((short)((uint)puVar8 >> 0x10),(ushort)(byte)puVar8);
          uVar10 = uVar10 - 1;
          iVar2 = iVar2 + 0x1b + uVar7;
        } while (uVar10 != 0);
      }
      if (*(int **)(iVar1 + 4) == (int *)0x0) break;
      param_1 = **(int **)(iVar1 + 4);
    }
  }
  return;
}

