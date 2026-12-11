// rea decompile_all
// name: FUN_0061409c
// address: 0x61409c
// body: available
// range: 0x61409c-0x614344 inclusive
// range: 0x61434c-0x614352 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6141ba (push 0x614345 followed by fs-segment stack chaining); handler 0x614345 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0061428b) */
/* WARNING: Removing unreachable block (ram,0x0061429a) */

void FUN_0061409c(undefined4 param_1,int *param_2)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  undefined1 uVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  undefined4 *in_FS_OFFSET;
  uint uStack_10154;
  int iStack_10150;
  undefined1 *puStack_1014c;
  byte abStack_10131 [32769];
  int local_8130;
  undefined1 *local_812c;
  undefined1 local_8128 [28596];
  undefined4 uStack_1174;
  undefined1 *puStack_1170;
  undefined4 uStack_116c;
  undefined1 *puStack_1168;
  undefined1 *puStack_1164;
  
  iVar6 = 0x10;
  do {
    iVar5 = iVar6;
    iVar6 = iVar5 + -1;
  } while (iVar5 + -1 != 0);
  puStack_1164 = (undefined1 *)0x6140d2;
  FUN_006157ec(iVar5);
  if (*(char *)(iVar5 + 0x34) == '\0') {
    uVar3 = 0;
  }
  else {
    puStack_1164 = (undefined1 *)0x6140ec;
    uVar3 = FUN_00618b34(*(undefined4 *)(iVar5 + 0x38));
  }
  puStack_1164 = (undefined1 *)0x61410b;
  FUN_00403aac(*(undefined4 *)(iVar5 + 0x18),*(undefined4 *)(iVar5 + 0x1c),uVar3);
  puStack_1164 = (undefined1 *)0x614121;
  iVar6 = (**(code **)(*param_2 + 0xc))(param_2,abStack_10131,1);
  if (iVar6 != 1) {
    return;
  }
  local_8130 = abStack_10131[0] + 1;
  local_812c = local_8128;
  puStack_1168 = &LAB_00614345;
  uStack_116c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_116c;
  puStack_1170 = (undefined1 *)0x6141c8;
  puStack_1164 = (undefined1 *)((int)register0x00000010 + -4);
  cVar4 = FUN_006164a8(iVar5);
  if (cVar4 == '\0') {
    puStack_1014c = *(undefined1 **)(iVar5 + 0x18);
    puStack_1170 = (undefined1 *)0x6142e1;
    uVar9 = FUN_006158e0(iVar5,4);
    puStack_1170 = (undefined1 *)0x6142f4;
    uVar7 = FUN_006158e0(iVar5,3);
    uStack_10154 = (uVar9 & 0xffff) * (uVar7 & 0xffff);
    if (-1 < (int)(uStack_10154 + -1)) {
      do {
        uStack_1174 = 0x61430c;
        puStack_1170 = (undefined1 *)((int)register0x00000010 + -4);
        iVar6 = FUN_00614060();
        if (iVar6 < 0) {
          puStack_1170 = (undefined1 *)0x614316;
          FUN_00404cfc();
          return;
        }
        *puStack_1014c = (char)iVar6;
        puStack_1014c = puStack_1014c + 1;
        uStack_10154 = uStack_10154 + -1;
      } while (uStack_10154 != 0);
    }
  }
  else {
    uVar9 = 0;
    iStack_10150 = 0;
    iVar6 = 8;
    puStack_1170 = (undefined1 *)0x6141ef;
    uStack_10154 = FUN_006158e0(iVar5,4);
    uStack_10154 = uStack_10154 & 0xffff;
    if (-1 < (int)(uStack_10154 - 1)) {
      do {
        puStack_1170 = (undefined1 *)0x614212;
        uVar7 = FUN_006158e0(iVar5,3);
        puStack_1014c = (undefined1 *)((uVar7 & 0xffff) * uVar9 + *(int *)(iVar5 + 0x18));
        puStack_1170 = (undefined1 *)0x614236;
        uVar7 = FUN_006158e0(iVar5,3);
        uVar7 = uVar7 & 0xffff;
        if (-1 < (int)(uVar7 - 1)) {
          do {
            uStack_1174 = 0x614245;
            puStack_1170 = (undefined1 *)((int)register0x00000010 + -4);
            iVar8 = FUN_00614060();
            if (iVar8 < 0) {
              puStack_1170 = (undefined1 *)0x61424f;
              FUN_00404cfc();
              return;
            }
            *puStack_1014c = (char)iVar8;
            puStack_1014c = puStack_1014c + 1;
            uVar7 = uVar7 - 1;
          } while (uVar7 != 0);
        }
        uVar9 = uVar9 + iVar6;
        puStack_1170 = (undefined1 *)0x614277;
        uVar7 = FUN_006158e0(iVar5,4);
        if ((int)(uVar7 & 0xffff) <= (int)uVar9) {
          do {
            if (0 < iStack_10150) {
              iVar6 = iVar6 >> 1;
            }
            iStack_10150 = iStack_10150 + 1;
            uVar9 = iVar6 >> 1;
            puStack_1170 = (undefined1 *)0x6142ad;
            uVar7 = FUN_006158e0(iVar5,4);
          } while ((uVar7 & 0xffff) <= uVar9);
        }
        uStack_10154 = uStack_10154 - 1;
      } while (uStack_10154 != 0);
    }
  }
  puVar2 = puStack_1164;
  uVar1 = uStack_116c;
  *in_FS_OFFSET = uStack_116c;
  puStack_1164 = (undefined1 *)0x61434c;
  uStack_116c = 0x614341;
  puStack_1168 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00614060(0,uVar1,puVar2);
  return;
}

