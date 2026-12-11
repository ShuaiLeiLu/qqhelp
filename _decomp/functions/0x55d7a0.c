// rea decompile_all
// name: FUN_0055d7a0
// address: 0x55d7a0
// body: available
// range: 0x55d7a0-0x55d9ee inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055d7a0(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  bool bVar8;
  int local_28;
  int local_24;
  int local_20;
  int local_18;
  
  if (param_2 != 0) {
    uVar4 = FUN_00403500();
    uVar4 = FUN_0055a950(uVar4,0xffffff01,0xff);
    FUN_0050bef4(*(undefined4 *)(param_1 + 0x7a80),&LAB_0050bff8,uVar4,0xff00ff);
    local_20 = FUN_00406858(*(undefined4 *)(param_1 + 0x788c));
    if (-1 < local_20 + -1) {
      local_28 = 0;
      do {
        iVar2 = *(int *)(*(int *)(param_1 + 0x788c) + local_28 * 0x38);
        if (iVar2 != 0) {
          FUN_0050bef4(iVar2,&LAB_0050bff8,uVar4,0xff00ff);
        }
        local_28 = local_28 + 1;
        local_20 = local_20 + -1;
      } while (local_20 != 0);
    }
    local_20 = FUN_00406858(*(undefined4 *)(param_1 + 0x7894));
    if (-1 < local_20 + -1) {
      local_28 = 0;
      do {
        iVar2 = *(int *)(param_1 + 0x7894);
        local_24 = 0;
        do {
          piVar1 = (int *)(iVar2 + local_28 * 300 + 0xc + local_24 * 0x38);
          local_18 = FUN_00406858(piVar1[8]);
          if (-1 < local_18 + -1) {
            iVar7 = 0;
            do {
              iVar3 = iVar7 * 0x11;
              uVar5 = FUN_0050c1d8(*(undefined4 *)(piVar1[8] + iVar3),uVar4);
              *(undefined4 *)(piVar1[8] + iVar3) = uVar5;
              uVar5 = FUN_0050c1d8(*(undefined4 *)(piVar1[8] + 4 + iVar3),uVar4);
              *(undefined4 *)(piVar1[8] + 4 + iVar3) = uVar5;
              iVar7 = iVar7 + 1;
              local_18 = local_18 + -1;
            } while (local_18 != 0);
          }
          if (*piVar1 != -1) {
            iVar7 = FUN_0050c1d8(*piVar1,uVar4);
            *piVar1 = iVar7;
          }
          if (piVar1[0xb] != -1) {
            iVar7 = FUN_0050c1d8(piVar1[0xb],uVar4);
            piVar1[0xb] = iVar7;
          }
          if (piVar1[1] != -1) {
            iVar7 = FUN_0050c1d8(piVar1[1],uVar4);
            piVar1[1] = iVar7;
          }
          if (piVar1[2] != -1) {
            iVar7 = FUN_0050c1d8(piVar1[2],uVar4);
            piVar1[2] = iVar7;
          }
          if (piVar1[3] != -1) {
            iVar7 = FUN_0050c1d8(piVar1[3],uVar4);
            piVar1[3] = iVar7;
          }
          if (piVar1[4] != -1) {
            iVar7 = FUN_0050c1d8(piVar1[4],uVar4);
            piVar1[4] = iVar7;
          }
          if (piVar1[5] != -1) {
            iVar7 = FUN_0050c1d8(piVar1[5],uVar4);
            piVar1[5] = iVar7;
          }
          local_24 = local_24 + 1;
        } while (local_24 != 2);
        local_28 = local_28 + 1;
        local_20 = local_20 + -1;
      } while (local_20 != 0);
    }
    uVar5 = FUN_0050c1d8(*(undefined4 *)(*(int *)(param_1 + 0x7888) + 0x20),uVar4);
    *(undefined4 *)(*(int *)(param_1 + 0x7888) + 0x20) = uVar5;
    uVar6 = 0;
    do {
      bVar8 = (byte)uVar6 < 0x1f;
      if ((byte)uVar6 < 0x20) {
        bVar8 = ((byte)(&DAT_0077afbc)[(int)(uVar6 & 0x7f) >> 3] >> (uVar6 & 7) & 1) != 0;
      }
      if (bVar8) {
        uVar5 = FUN_0050c1d8(*(undefined4 *)(param_1 + 0x7ab4 + (uVar6 & 0x7f) * 4),uVar4);
        *(undefined4 *)(param_1 + 0x7ab4 + (uVar6 & 0x7f) * 4) = uVar5;
      }
      uVar6 = uVar6 + 1;
    } while ((char)uVar6 != '\x1c');
  }
  return;
}

