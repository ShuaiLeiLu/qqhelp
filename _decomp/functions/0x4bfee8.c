// rea decompile_all
// name: FUN_004bfee8
// address: 0x4bfee8
// body: available
// range: 0x4bfee8-0x4c03bb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004bfee8(int param_1,undefined4 *param_2,int param_3,byte param_4,int param_5,
                 undefined2 *param_6)

{
  undefined1 *puVar1;
  byte bVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined2 extraout_var_03;
  undefined2 extraout_var_04;
  undefined2 extraout_var_05;
  undefined2 extraout_var_06;
  undefined2 extraout_var_07;
  undefined2 extraout_var_08;
  int local_48;
  undefined2 *local_40;
  undefined2 *local_3c;
  undefined2 *local_38;
  undefined2 *local_34;
  undefined2 *local_30;
  byte *local_2c;
  byte *local_28;
  byte *local_24;
  
  uVar7 = 0x80;
  uVar6 = (uint)((*(byte *)(param_1 + 0x141) & 1) != 0);
  if (*(char *)(param_1 + 5) == '\b') {
    if (param_3 == 0) {
      local_24 = (byte *)*param_2;
      local_28 = local_24 + 1;
      local_2c = local_24 + 2;
      local_48 = 3;
    }
    else {
      local_24 = (byte *)*param_2;
      local_28 = (byte *)param_2[1];
      local_2c = (byte *)param_2[2];
      local_48 = 1;
    }
    if (*(char *)(param_1 + 6) == '\b') {
      for (; param_5 != 0; param_5 = param_5 + -1) {
        if ((param_4 & (byte)uVar7) == 0) {
          local_3c = (undefined2 *)((int)param_6 + uVar6 + 3);
        }
        else {
          uVar8 = (uint)*local_24;
          local_24 = local_24 + local_48;
          bVar2 = *local_28;
          local_28 = local_28 + local_48;
          bVar3 = *local_2c;
          local_2c = local_2c + local_48;
          uVar4 = FUN_004ba190(*(int *)(*(int *)(param_1 + 0x120) + (uint)bVar3 * 4) + uVar8);
          *(undefined1 *)param_6 = uVar4;
          puVar1 = (undefined1 *)((int)param_6 + uVar6 + 1);
          uVar4 = FUN_004ba190(*(int *)(*(int *)(param_1 + 300) + (uint)bVar2 * 4) + uVar8 +
                               *(int *)(*(int *)(param_1 + 0x128) + (uint)bVar3 * 4));
          *puVar1 = uVar4;
          uVar4 = FUN_004ba190(*(int *)(*(int *)(param_1 + 0x124) + (uint)bVar2 * 4) + uVar8);
          puVar1[1] = uVar4;
          local_3c = (undefined2 *)(puVar1 + 2);
        }
        uVar7 = (uint)(byte)((byte)(uVar7 >> 1) | (byte)(uVar7 << 7));
        param_6 = local_3c;
      }
    }
    else if (*(char *)(param_1 + 6) == '\x10') {
      for (; param_5 != 0; param_5 = param_5 + -1) {
        if ((param_4 & (byte)uVar7) == 0) {
          local_40 = param_6 + uVar6 + 3;
        }
        else {
          uVar8 = (uint)*local_24;
          local_24 = local_24 + local_48;
          bVar2 = *local_28;
          local_28 = local_28 + local_48;
          bVar3 = *local_2c;
          local_2c = local_2c + local_48;
          uVar4 = FUN_004ba190(*(int *)(*(int *)(param_1 + 0x120) + (uint)bVar3 * 4) + uVar8);
          uVar5 = FUN_004b934c(uVar4,CONCAT22(extraout_var_04,0xffff),CONCAT22(extraout_var,0xff));
          *param_6 = uVar5;
          param_6 = param_6 + uVar6 + 1;
          uVar4 = FUN_004ba190(*(int *)(*(int *)(param_1 + 300) + (uint)bVar2 * 4) + uVar8 +
                               *(int *)(*(int *)(param_1 + 0x128) + (uint)bVar3 * 4));
          uVar5 = FUN_004b934c(uVar4,CONCAT22(extraout_var_05,0xffff),CONCAT22(extraout_var_00,0xff)
                              );
          *param_6 = uVar5;
          uVar4 = FUN_004ba190(*(int *)(*(int *)(param_1 + 0x124) + (uint)bVar2 * 4) + uVar8);
          uVar5 = FUN_004b934c(uVar4,CONCAT22(extraout_var_06,0xffff),CONCAT22(extraout_var_01,0xff)
                              );
          param_6[1] = uVar5;
          local_40 = param_6 + 2;
        }
        uVar7 = (uint)(byte)((byte)(uVar7 >> 1) | (byte)(uVar7 << 7));
        param_6 = local_40;
      }
    }
  }
  else if (*(char *)(param_1 + 5) == '\x10') {
    if (param_3 == 0) {
      local_30 = (undefined2 *)*param_2;
      local_34 = local_30 + 1;
      local_38 = local_30 + 2;
      local_48 = 3;
    }
    else {
      local_30 = (undefined2 *)*param_2;
      local_34 = (undefined2 *)param_2[1];
      local_38 = (undefined2 *)param_2[2];
      local_48 = 1;
    }
    if (*(char *)(param_1 + 6) == '\b') {
      for (; param_5 != 0; param_5 = param_5 + -1) {
        if ((param_4 & (byte)uVar7) == 0) {
          local_3c = (undefined2 *)((int)param_6 + uVar6 + 3);
        }
        else {
          uVar8 = FUN_004b934c(CONCAT22((short)((uint)local_30 >> 0x10),*local_30),0xff,0xffff);
          uVar8 = uVar8 & 0xffff;
          local_30 = local_30 + local_48;
          uVar9 = FUN_004b934c(CONCAT22((short)((uint)local_34 >> 0x10),*local_34),
                               CONCAT22(extraout_var_07,0xff),CONCAT22(extraout_var_02,0xffff));
          local_34 = local_34 + local_48;
          uVar10 = FUN_004b934c(CONCAT22((short)((uint)local_38 >> 0x10),*local_38),
                                CONCAT22(extraout_var_08,0xff),CONCAT22(extraout_var_03,0xffff));
          local_38 = local_38 + local_48;
          uVar4 = FUN_004ba190(*(int *)(*(int *)(param_1 + 0x120) + (uVar10 & 0xffff) * 4) + uVar8);
          *(undefined1 *)param_6 = uVar4;
          puVar1 = (undefined1 *)((int)param_6 + uVar6 + 1);
          uVar4 = FUN_004ba190(*(int *)(*(int *)(param_1 + 300) + (uVar9 & 0xffff) * 4) + uVar8 +
                               *(int *)(*(int *)(param_1 + 0x128) + (uVar10 & 0xffff) * 4));
          *puVar1 = uVar4;
          uVar4 = FUN_004ba190(*(int *)(*(int *)(param_1 + 0x124) + (uVar9 & 0xffff) * 4) + uVar8);
          puVar1[1] = uVar4;
          local_3c = (undefined2 *)(puVar1 + 2);
        }
        uVar7 = (uint)(byte)((byte)(uVar7 >> 1) | (byte)(uVar7 << 7));
        param_6 = local_3c;
      }
    }
    else if (*(char *)(param_1 + 6) == '\x10') {
      for (; param_5 != 0; param_5 = param_5 + -1) {
        if ((param_4 & (byte)uVar7) == 0) {
          local_40 = param_6 + uVar6 + 3;
        }
        else {
          uVar5 = FUN_004034f4();
          *param_6 = uVar5;
          param_6 = param_6 + uVar6 + 1;
          uVar5 = FUN_004034f4();
          *param_6 = uVar5;
          uVar5 = FUN_004034f4();
          param_6[1] = uVar5;
          local_40 = param_6 + 2;
        }
        uVar7 = (uint)(byte)((byte)(uVar7 >> 1) | (byte)(uVar7 << 7));
        param_6 = local_40;
      }
    }
  }
  return;
}

