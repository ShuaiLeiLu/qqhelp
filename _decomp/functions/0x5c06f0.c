// rea decompile_all
// name: FUN_005c06f0
// address: 0x5c06f0
// body: available
// range: 0x5c06f0-0x5c09a9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c0725 (push 0x5c09aa followed by fs-segment stack chaining); handler 0x5c09aa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x005c074b) */

void FUN_005c06f0(int param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 *param_5)

{
  bool bVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  uint extraout_EDX;
  int unaff_ESI;
  undefined *puVar7;
  undefined *puVar8;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar9;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined *local_44;
  undefined4 local_40;
  undefined *local_3c;
  undefined4 *local_38;
  undefined *puStack_34;
  undefined4 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined *local_14;
  undefined4 local_c;
  undefined4 local_8;
  
  local_8 = 10;
  do {
    local_c = 0;
    local_8 = local_8 + -1;
  } while (local_8 != 0);
  LOCK();
  UNLOCK();
  local_24 = (undefined1 *)0x5c071a;
  local_38 = param_2;
  FUN_0040578c(param_2);
  local_28 = &LAB_005c09aa;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  if (param_1 == 0) {
    puStack_30 = (undefined4 *)0x5c0734;
    local_24 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_004052dc(param_4);
  }
  else {
    puStack_30 = (undefined4 *)0x5c0745;
    local_24 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_005b06b0(param_5,param_1,(int)register0x00000010 + -0x1c);
    puStack_30 = (undefined4 *)0x5c0767;
    FUN_005c069c(0x20,0x7e,&local_40);
    puStack_30 = (undefined4 *)0x5c0773;
    FUN_005c069c(0x21,0x3c,(int)register0x00000010 + -0x20);
    puStack_30 = (undefined4 *)0x5c077d;
    FUN_0059a1b4((int)register0x00000010 + -0x20,0x3e);
    puStack_30 = (undefined4 *)0xffffffff;
    puStack_34 = (undefined *)0x5c078b;
    FUN_005c069c(0x40,0x5e,&local_44);
    puStack_34 = (undefined *)0x5c0798;
    FUN_0059a154((int)register0x00000010 + -0x20,local_44,0);
    puStack_30 = (undefined4 *)0xffffffff;
    puStack_34 = (undefined *)0x5c07a6;
    FUN_005c069c(0x60,0x7e,&local_48);
    puStack_34 = (undefined *)0x5c07b3;
    FUN_0059a154((int)register0x00000010 + -0x20,local_48,0);
    puStack_30 = &local_24;
    puStack_34 = (undefined *)0x5c07bf;
    FUN_005971b8(&local_4c);
    uVar9 = 1;
    puStack_34 = (undefined *)0x5c07cc;
    FUN_005996b8(local_38,local_4c);
    puStack_34 = &DAT_005c09c4;
    local_38 = param_5;
    local_3c = &DAT_005c09d0;
    local_40 = 0x5c07e2;
    FUN_004054c4(&local_50,extraout_EDX & 0xffffff00);
    local_40 = local_50;
    local_44 = &DAT_005c09d0;
    local_48 = 0x5c07f7;
    FUN_0040565c(&local_c,5);
    puStack_30 = (undefined4 *)0x5c0804;
    FUN_00405374(&local_28,&LAB_005c09dc);
    puStack_30 = (undefined4 *)0x5c080e;
    FUN_005c003c(param_1,&local_54);
    puStack_30 = (undefined4 *)0x5c0818;
    FUN_004056e8(local_54,param_1);
    if (!(bool)uVar9) {
      puStack_30 = (undefined4 *)0x5c0826;
      uVar4 = FUN_0059a514(0x3d,local_40,0);
      puStack_30 = (undefined4 *)0x5c0835;
      FUN_0059a2c8(&local_40,1,uVar4);
    }
    puStack_30 = (undefined4 *)0x5c083d;
    iVar5 = FUN_00406858(unaff_ESI);
    puVar7 = (undefined *)0x0;
    puStack_30 = (undefined4 *)0x5c084a;
    FUN_004052dc(&local_8);
    local_14 = (undefined *)0xffffffff;
    puVar8 = puVar7;
    if (0 < iVar5) {
      do {
        for (; ((int)puVar7 < iVar5 &&
               (((cVar3 = puVar7[unaff_ESI], (byte)(cVar3 - 9U) < 2 || (cVar3 == '\r')) ||
                (cVar3 == ' ')))); puVar7 = puVar7 + 1) {
        }
        bVar1 = false;
        local_3c = puVar7;
        for (; (((int)puVar7 < iVar5 && (cVar3 = puVar7[unaff_ESI], 1 < (byte)(cVar3 - 9U))) &&
               ((cVar3 != '\r' && (cVar3 != ' ')))); puVar7 = puVar7 + 1) {
          puStack_30 = (undefined4 *)0x5c088c;
          cVar3 = FUN_0059a5a4(unaff_ESI,puVar7,local_40);
          if (cVar3 == '\0') {
LAB_005c08a1:
            bVar1 = true;
          }
          else {
            puStack_30 = (undefined4 *)0x5c089d;
            cVar3 = FUN_0059a5a4(unaff_ESI,puVar7,local_24);
            if (cVar3 != '\0') goto LAB_005c08a1;
          }
        }
        if (bVar1) {
          if (local_14 == (undefined *)0xffffffff) {
            puStack_30 = (undefined4 *)0x0;
            puStack_34 = (undefined *)0x0;
            local_38 = &local_58;
            iVar6 = (int)local_3c - (int)puVar8;
            local_3c = (undefined *)0x5c08de;
            FUN_00599b78(unaff_ESI,puVar8,iVar6);
            local_3c = (undefined *)0x5c08e9;
            FUN_004055a4(&local_8,local_58);
            local_14 = local_3c;
          }
        }
        else {
          if (local_14 != (undefined *)0xffffffff) {
            puStack_34 = (undefined *)0x5c08ff;
            puStack_30 = (undefined4 *)((int)register0x00000010 + -4);
            FUN_005c0240(puVar8);
          }
          puStack_30 = (undefined4 *)0x0;
          puStack_34 = (undefined *)0x0;
          local_38 = &local_5c;
          local_3c = (undefined *)0x5c0916;
          FUN_00599b78(unaff_ESI,puVar8,(int)puVar7 - (int)puVar8);
          local_3c = (undefined *)0x5c0921;
          FUN_004055a4(&local_8,local_5c);
        }
        puVar8 = puVar7;
      } while ((int)puVar7 < iVar5);
    }
    if (local_14 != (undefined *)0xffffffff) {
      puStack_34 = (undefined *)0x5c0938;
      puStack_30 = (undefined4 *)((int)register0x00000010 + -4);
      FUN_005c0240(puVar7);
    }
    puStack_30 = (undefined4 *)0x5c0944;
    FUN_00405330(param_4,local_8);
  }
  puVar2 = local_24;
  *in_FS_OFFSET = uStack_2c;
  local_24 = &LAB_005c09b1;
  local_28 = (undefined1 *)0x5c095e;
  FUN_00405300(&local_5c,4,puVar2);
  local_28 = (undefined1 *)0x5c0966;
  FUN_00407300(&local_4c);
  local_28 = (undefined1 *)0x5c0979;
  FUN_00405f54(&local_48,PTR_DAT_005952f4,3);
  local_28 = (undefined1 *)0x5c0981;
  FUN_004052dc(&local_38);
  local_28 = (undefined1 *)0x5c0989;
  FUN_004052dc(&local_28);
  local_28 = (undefined1 *)0x5c099c;
  FUN_00405f54(&local_24,PTR_DAT_005952f4,3);
  local_28 = (undefined1 *)0x5c09a9;
  FUN_00405300(&local_c,2);
  return;
}

