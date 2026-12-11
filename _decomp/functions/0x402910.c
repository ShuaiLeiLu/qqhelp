// rea decompile_all
// name: FUN_00402910
// address: 0x402910
// body: available
// range: 0x402910-0x402b12 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00402910(int param_1,int param_2)

{
  char cVar1;
  uint *puVar2;
  byte *pbVar3;
  undefined3 uVar5;
  undefined4 uVar4;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  uint *local_18;
  
  uVar6 = param_2 + 7U & 0xfffffffc;
  if ((int)uVar6 < 0xc) {
    uVar6 = 0xc;
  }
  puVar2 = (uint *)(param_1 + -4);
  uVar8 = *puVar2 & 0x7ffffffc;
  pbVar3 = (byte *)((int)puVar2 + uVar8);
  if (uVar8 == uVar6) {
    uVar4 = CONCAT31((int3)((uint)pbVar3 >> 8),1);
  }
  else {
    uVar5 = (undefined3)((uint)puVar2 >> 8);
    if ((int)uVar6 < (int)uVar8) {
      uVar7 = uVar8 - uVar6;
      if (pbVar3 == DAT_00788620) {
        DAT_00788620 = DAT_00788620 + -uVar7;
        DAT_0078861c = DAT_0078861c + uVar7;
        if (DAT_0078861c < 0xc) {
          DAT_00788620 = DAT_00788620 + uVar7;
          DAT_0078861c = DAT_0078861c - uVar7;
          uVar6 = uVar8;
        }
      }
      else {
        if ((*pbVar3 & 2) == 0) {
          uVar7 = uVar7 + *(int *)(pbVar3 + 8);
          FUN_00401f08(pbVar3);
        }
        if ((int)uVar7 < 0xc) {
          uVar6 = uVar8;
        }
        else {
          *(uint *)((int)puVar2 + uVar6) = uVar7 | 2;
          FUN_0040201c((uint *)((int)puVar2 + uVar6) + 1);
        }
      }
LAB_00402aee:
      _DAT_007885b8 = _DAT_007885b8 + (uVar6 - uVar8);
      *puVar2 = uVar6 | *puVar2 & 0x80000003;
      uVar4 = CONCAT31(uVar5,1);
    }
    else {
      do {
        local_18 = (uint *)((int)puVar2 + uVar8);
        iVar9 = uVar6 - uVar8;
        if (local_18 == (uint *)DAT_00788620) {
          if (iVar9 <= DAT_0078861c) {
            DAT_0078861c = DAT_0078861c - iVar9;
            DAT_00788620 = DAT_00788620 + iVar9;
            if (DAT_0078861c < 0xc) {
              DAT_00788620 = DAT_00788620 + DAT_0078861c;
              uVar6 = uVar6 + DAT_0078861c;
              DAT_0078861c = 0;
            }
            _DAT_007885b8 = _DAT_007885b8 + (uVar6 - uVar8);
            *puVar2 = uVar6 | *puVar2 & 0x80000003;
            return CONCAT31(uVar5,1);
          }
          FUN_004022d4();
        }
        local_18 = (uint *)((int)puVar2 + uVar8);
        if ((*local_18 & 2) == 0) {
          uVar7 = local_18[2];
          if (iVar9 <= (int)uVar7) {
            FUN_00401f08(local_18);
            iVar9 = uVar7 - iVar9;
            if (iVar9 < 0xc) {
              uVar6 = uVar6 + iVar9;
              *(uint *)((int)puVar2 + uVar6) = *(uint *)((int)puVar2 + uVar6) & 0xfffffffe;
            }
            else {
              FUN_004021dc((int)puVar2 + uVar6,iVar9);
            }
            goto LAB_00402aee;
          }
          local_18 = (uint *)((int)local_18 + uVar7);
          iVar9 = iVar9 - uVar7;
        }
      } while (((*local_18 & 0x80000000) != 0) &&
              (cVar1 = FUN_004023d8((byte *)((*local_18 & 0x7ffffffc) + (int)local_18),iVar9),
              cVar1 != '\0'));
      uVar4 = 0;
    }
  }
  return uVar4;
}

