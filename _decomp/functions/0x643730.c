// rea decompile_all
// name: FUN_00643730
// address: 0x643730
// body: available
// range: 0x643730-0x643a68 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x643763 (push 0x643a69 followed by fs-segment stack chaining); handler 0x643a69 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00643730(int *param_1,undefined4 *param_2,undefined1 param_3)

{
  byte bVar1;
  char cVar2;
  undefined1 *puVar3;
  uint uVar4;
  int iVar5;
  undefined4 *puVar6;
  byte *pbVar7;
  undefined4 *in_FS_OFFSET;
  bool bVar8;
  byte bVar9;
  undefined4 uStack_158;
  undefined1 *puStack_154;
  undefined1 *puStack_150;
  byte local_140 [256];
  undefined4 local_40;
  byte local_3c [32];
  int local_1c;
  undefined1 local_15;
  undefined4 *local_14;
  int local_10;
  char local_a;
  undefined1 local_9;
  undefined4 local_8;
  
  bVar9 = 0;
  puStack_150 = local_3c + 0x38;
  local_40 = 0;
  if (param_2 != (undefined4 *)0x0) {
    *param_2 = 0;
  }
  puStack_154 = &LAB_00643a69;
  uStack_158 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_158;
  local_10 = 0;
  local_a = '\0';
  local_14 = param_2;
  local_9 = param_3;
  local_8 = param_1;
LAB_0064376f:
  while( true ) {
    uVar4 = (uint)*(byte *)*param_1;
    if (uVar4 < 0x29) break;
    if (uVar4 < 0x30) {
      if (uVar4 == 0x2c) goto LAB_0064392e;
      if (uVar4 == 0x2e) {
        if (local_10 != 0) {
          FUN_004053cc(local_14,local_10,*param_1 - local_10);
          local_15 = 1;
          goto LAB_00643a53;
        }
        local_a = '\x01';
        *param_1 = *param_1 + 1;
      }
      else {
        if (uVar4 != 0x2f) goto LAB_00643a45;
        FUN_00643714();
        *param_1 = *param_1 + 1;
        if ((*(char *)*param_1 == '*') || (*(char *)*param_1 == '/')) goto LAB_006438c5;
      }
    }
    else if (uVar4 - 0x30 < 10) {
      if (local_10 == 0) {
        local_10 = *param_1;
        while ((*(char *)*param_1 == '.' || ((byte)(*(char *)*param_1 - 0x30U) < 10))) {
          *param_1 = *param_1 + 1;
        }
        FUN_004053cc(local_14,local_10,*param_1 - local_10);
        local_15 = 0x16;
        goto LAB_00643a53;
      }
      *param_1 = *param_1 + 1;
    }
    else if (uVar4 - 0x3c < 3) {
      if (local_10 == 0) {
        local_10 = *param_1;
        while ((byte)(*(char *)*param_1 - 0x3cU) < 3) {
          *param_1 = *param_1 + 1;
        }
        FUN_004053cc(local_14,local_10,*param_1 - local_10);
        local_15 = 0xf;
        goto LAB_00643a53;
      }
      *param_1 = *param_1 + 1;
    }
    else {
      if (uVar4 == 0x60) goto LAB_006437fd;
LAB_00643a45:
      FUN_00643714();
      *param_1 = *param_1 + 1;
    }
  }
  if (uVar4 != 0x28) {
    if (0x20 < uVar4) {
      if ((uVar4 != 0x22) && (uVar4 != 0x27)) goto LAB_00643a45;
LAB_006437fd:
      FUN_00643714();
      bVar1 = *(byte *)*param_1;
      local_1c = *param_1;
      do {
        *param_1 = *param_1 + 1;
        puVar6 = &DAT_00643a7c;
        pbVar7 = local_3c;
        for (iVar5 = 8; iVar5 != 0; iVar5 = iVar5 + -1) {
          *(undefined4 *)pbVar7 = *puVar6;
          puVar6 = puVar6 + (uint)bVar9 * -2 + 1;
          pbVar7 = pbVar7 + ((uint)bVar9 * -2 + 1) * 4;
        }
        local_3c[(int)(uint)bVar1 >> 3] = local_3c[(int)(uint)bVar1 >> 3] | '\x01' << (bVar1 & 7);
      } while ((local_3c[(int)(uint)*(byte *)*param_1 >> 3] >> (*(byte *)*param_1 & 7) & 1) == 0);
      if (*(char *)*param_1 != '\0') {
        *param_1 = *param_1 + 1;
        FUN_004053cc(local_14,local_10,*param_1 - local_10);
        local_1c = FUN_0040579c(*local_14);
        FUN_0040cd3c(&local_1c,bVar1,&local_40);
        FUN_00405330(local_14,local_40);
        if (local_a == '\0') {
          if (*(char *)*param_1 == '.') {
            local_15 = 1;
          }
          else {
            local_15 = 0x10;
          }
        }
        else {
          local_15 = 2;
        }
        goto LAB_00643a53;
      }
      *param_1 = local_1c;
      *param_1 = *param_1 + 1;
      goto LAB_0064376f;
    }
    if (uVar4 != 0x20) {
      if (uVar4 == 0) {
        if (local_10 == 0) {
          local_15 = 0xe;
          FUN_004052dc(local_14);
        }
        else {
          FUN_004053cc(local_14,local_10,*param_1 - local_10);
          local_15 = FUN_006432cc(local_14);
        }
        goto LAB_00643a53;
      }
      if ((uVar4 != 10) && (uVar4 != 0xd)) goto LAB_00643a45;
    }
  }
LAB_0064392e:
  if (local_10 != 0) {
    FUN_004053cc(local_14,local_10,*param_1 - local_10);
    local_15 = FUN_006432cc(local_14);
    goto LAB_00643a53;
  }
  while ((((cVar2 = *(char *)*param_1, cVar2 == '\n' || (cVar2 == '\r')) || (cVar2 == ' ')) ||
         ((cVar2 == '(' || (cVar2 == ','))))) {
    *param_1 = *param_1 + 1;
  }
  goto LAB_0064376f;
LAB_006438c5:
  if (*(char *)*param_1 == '*') {
    do {
      *param_1 = *param_1 + 1;
      FUN_00403d74(local_140,*param_1);
      bVar8 = local_140[0] == 0xffffffff;
      FUN_00403a3c(local_140,&DAT_00643a9c);
      if (bVar8) break;
    } while ((*(char *)*param_1 != '*') || (*(char *)(*param_1 + 1) != '/'));
  }
  else {
    while (((cVar2 = *(char *)*param_1, cVar2 != '\0' && (cVar2 != '\n')) && (cVar2 != '\r'))) {
      *param_1 = *param_1 + 1;
    }
  }
  FUN_004053cc(local_14,local_10,*param_1 - local_10);
  local_15 = 0x18;
LAB_00643a53:
  puVar3 = puStack_150;
  *in_FS_OFFSET = uStack_158;
  puStack_150 = &LAB_00643a70;
  puStack_154 = (undefined1 *)0x643a68;
  FUN_004052dc(&local_40,uStack_158,puVar3);
  return;
}

