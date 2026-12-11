// rea decompile_all
// name: FUN_005fe3d8
// address: 0x5fe3d8
// body: available
// range: 0x5fe3d8-0x5fe47a inclusive
// range: 0x5fe5f8-0x5fe620 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_005fe3d8(int *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  bool bVar4;
  
  puVar2 = (undefined4 *)(**(code **)param_1[1])(param_1,1,0xc);
  param_1[0x57] = (int)puVar2;
  *puVar2 = &DAT_005fe3d4;
  iVar1 = param_1[10];
  if (iVar1 == 1) {
    uVar3 = 0;
    if (param_1[9] != 1) {
      *(undefined4 *)(*param_1 + 0x14) = 9;
      uVar3 = (**(code **)*param_1)();
    }
  }
  else {
    uVar3 = iVar1 - 4;
    if (iVar1 - 2U < 2) {
      if (param_1[9] != 3) {
        *(undefined4 *)(*param_1 + 0x14) = 9;
        uVar3 = (**(code **)*param_1)();
      }
    }
    else {
      bVar4 = uVar3 < 2;
      uVar3 = iVar1 - 6;
      if (bVar4) {
        if (param_1[9] != 4) {
          *(undefined4 *)(*param_1 + 0x14) = 9;
          uVar3 = (**(code **)*param_1)();
        }
      }
      else if (param_1[9] < 1) {
        *(undefined4 *)(*param_1 + 0x14) = 9;
        uVar3 = (**(code **)*param_1)();
      }
    }
  }
  switch(param_1[0xf]) {
  default:
    if ((param_1[0xf] != param_1[10]) || (uVar3 = param_1[0xe], uVar3 != param_1[9])) {
      *(undefined4 *)(*param_1 + 0x14) = 0x1b;
      uVar3 = (**(code **)*param_1)();
    }
    puVar2[1] = FUN_005fe360;
    return uVar3;
  case 1:
    break;
  case 2:
    if (param_1[0xe] != 3) {
      *(undefined4 *)(*param_1 + 0x14) = 10;
      uVar3 = (**(code **)*param_1)();
    }
    if (param_1[10] == 2) {
      puVar2[1] = FUN_005fe360;
      return uVar3;
    }
    *(undefined4 *)(*param_1 + 0x14) = 0x1b;
    uVar3 = (**(code **)*param_1)();
    return uVar3;
  case 3:
    if (param_1[0xe] != 3) {
      *(undefined4 *)(*param_1 + 0x14) = 10;
      uVar3 = (**(code **)*param_1)();
    }
    if (param_1[10] == 2) {
      *puVar2 = 0x5fdf9c;
      puVar2[1] = FUN_005fe03c;
      return uVar3;
    }
    if (param_1[10] == 3) {
      puVar2[1] = FUN_005fe360;
      return uVar3;
    }
    *(undefined4 *)(*param_1 + 0x14) = 0x1b;
    uVar3 = (**(code **)*param_1)();
    return uVar3;
  case 4:
    if (param_1[0xe] != 4) {
      *(undefined4 *)(*param_1 + 0x14) = 10;
      uVar3 = (**(code **)*param_1)();
    }
    if (param_1[10] == 4) {
      puVar2[1] = FUN_005fe360;
      return uVar3;
    }
    *(undefined4 *)(*param_1 + 0x14) = 0x1b;
    uVar3 = (**(code **)*param_1)();
    return uVar3;
  case 5:
    if (param_1[0xe] != 4) {
      *(undefined4 *)(*param_1 + 0x14) = 10;
      uVar3 = (**(code **)*param_1)();
    }
    if (param_1[10] == 4) {
      *puVar2 = 0x5fdf9c;
      puVar2[1] = FUN_005fe1d0;
      return uVar3;
    }
    if (param_1[10] == 5) {
      puVar2[1] = FUN_005fe360;
      return uVar3;
    }
    *(undefined4 *)(*param_1 + 0x14) = 0x1b;
    uVar3 = (**(code **)*param_1)();
    return uVar3;
  }
  if (param_1[0xe] != 1) {
    *(undefined4 *)(*param_1 + 0x14) = 10;
    uVar3 = (**(code **)*param_1)();
  }
  if (param_1[10] == 1) {
    puVar2[1] = FUN_005fe314;
    return uVar3;
  }
  if (param_1[10] == 2) {
    *puVar2 = 0x5fdf9c;
    puVar2[1] = FUN_005fe144;
    return uVar3;
  }
  if (param_1[10] == 3) {
    puVar2[1] = FUN_005fe314;
    return uVar3;
  }
  *(undefined4 *)(*param_1 + 0x14) = 0x1b;
  uVar3 = (**(code **)*param_1)();
  return uVar3;
}

