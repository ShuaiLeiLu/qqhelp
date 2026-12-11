// rea decompile_all
// name: FUN_004bd35c
// address: 0x4bd35c
// body: available
// range: 0x4bd35c-0x4bd8e6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004bd35c(int param_1,undefined4 *param_2,int param_3,byte param_4,int param_5,
                 short *param_6)

{
  undefined1 uVar1;
  short sVar2;
  uint uVar3;
  uint uVar4;
  undefined2 uVar6;
  uint uVar5;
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
  undefined2 extraout_var_09;
  undefined2 extraout_var_10;
  undefined2 extraout_var_11;
  undefined2 extraout_var_12;
  undefined2 extraout_var_13;
  undefined2 extraout_var_14;
  undefined2 extraout_var_15;
  undefined2 uVar7;
  int iVar8;
  short *local_2c;
  short *local_28;
  short *local_24;
  short *local_20;
  short *local_1c;
  short *local_18;
  byte *local_14;
  byte *local_10;
  byte *local_c;
  byte *local_8;
  
  uVar4 = 0x80;
  uVar3 = (uint)((*(byte *)(param_1 + 0x141) & 1) != 0);
  if (*(char *)(param_1 + 5) == '\b') {
    if (param_3 == 3) {
      local_8 = (byte *)*param_2;
      local_c = (byte *)param_2[1];
      local_10 = (byte *)param_2[2];
      local_14 = (byte *)param_2[3];
      iVar8 = 1;
    }
    else {
      local_8 = (byte *)*param_2;
      local_c = local_8 + 1;
      local_10 = local_8 + 2;
      local_14 = local_8 + 3;
      iVar8 = 4;
    }
    if (*(char *)(param_1 + 6) == '\b') {
      for (; param_5 != 0; param_5 = param_5 + -1) {
        if ((param_4 & (byte)uVar4) == 0) {
          local_28 = (short *)((int)param_6 + uVar3 + 3);
        }
        else {
          uVar5 = FUN_004b934c(*local_8,*local_14,0xff);
          uVar1 = FUN_004ba190(0xff - (((uint)*local_8 - (uVar5 & 0xffff)) + (uint)*local_14));
          *(undefined1 *)param_6 = uVar1;
          uVar5 = FUN_004b934c(*local_c,*local_14,CONCAT22(extraout_var,0xff));
          uVar1 = FUN_004ba190(0xff - (((uint)*local_c - (uVar5 & 0xffff)) + (uint)*local_14));
          *(undefined1 *)((int)param_6 + 1) = uVar1;
          uVar5 = FUN_004b934c(*local_10,*local_14,CONCAT22(extraout_var_00,0xff));
          uVar1 = FUN_004ba190(0xff - (((uint)*local_10 - (uVar5 & 0xffff)) + (uint)*local_14));
          *(undefined1 *)(param_6 + 1) = uVar1;
          local_28 = (short *)((int)(param_6 + 1) + uVar3 + 1);
          local_8 = local_8 + iVar8;
          local_c = local_c + iVar8;
          local_10 = local_10 + iVar8;
          local_14 = local_14 + iVar8;
        }
        uVar4 = (uint)(byte)((byte)(uVar4 >> 1) | (byte)(uVar4 << 7));
        param_6 = local_28;
      }
    }
    else if (*(char *)(param_1 + 6) == '\x10') {
      for (; param_5 != 0; param_5 = param_5 + -1) {
        if ((param_4 & (byte)uVar4) == 0) {
          local_2c = param_6 + uVar3 + 3;
        }
        else {
          uVar5 = FUN_004b934c(*local_8,*local_14,0xff);
          uVar1 = FUN_004ba190(0xff - (((uint)*local_8 - (uVar5 & 0xffff)) + (uint)*local_14));
          sVar2 = FUN_004b934c(uVar1,CONCAT22(extraout_var_13,0xffff),CONCAT22(extraout_var_01,0xff)
                              );
          *param_6 = sVar2;
          uVar5 = FUN_004b934c(*local_c,*local_14,CONCAT22(extraout_var_02,0xff));
          uVar1 = FUN_004ba190(0xff - (((uint)*local_c - (uVar5 & 0xffff)) + (uint)*local_14));
          sVar2 = FUN_004b934c(uVar1,CONCAT22(extraout_var_14,0xffff),CONCAT22(extraout_var_03,0xff)
                              );
          param_6[1] = sVar2;
          uVar5 = FUN_004b934c(*local_10,*local_14,CONCAT22(extraout_var_04,0xff));
          uVar1 = FUN_004ba190(0xff - (((uint)*local_10 - (uVar5 & 0xffff)) + (uint)*local_14));
          sVar2 = FUN_004b934c(uVar1,CONCAT22(extraout_var_15,0xffff),CONCAT22(extraout_var_05,0xff)
                              );
          param_6[2] = sVar2;
          local_2c = param_6 + 2 + uVar3 + 1;
          local_8 = local_8 + iVar8;
          local_c = local_c + iVar8;
          local_10 = local_10 + iVar8;
          local_14 = local_14 + iVar8;
        }
        uVar4 = (uint)(byte)((byte)(uVar4 >> 1) | (byte)(uVar4 << 7));
        param_6 = local_2c;
      }
    }
  }
  else if (*(char *)(param_1 + 5) == '\x10') {
    if (param_3 == 3) {
      local_18 = (short *)*param_2;
      local_1c = (short *)param_2[1];
      local_20 = (short *)param_2[2];
      local_24 = (short *)param_2[3];
      iVar8 = 1;
    }
    else {
      local_18 = (short *)*param_2;
      local_1c = local_18 + 1;
      local_20 = local_18 + 2;
      local_24 = local_18 + 3;
      iVar8 = 4;
    }
    if (*(char *)(param_1 + 6) == '\b') {
      for (; param_5 != 0; param_5 = param_5 + -1) {
        if ((param_4 & (byte)uVar4) == 0) {
          local_28 = (short *)((int)param_6 + uVar3 + 3);
        }
        else {
          uVar6 = (undefined2)((uint)local_18 >> 0x10);
          sVar2 = FUN_004b934c(CONCAT22(uVar6,*local_18),*local_24,0xffff);
          uVar7 = (undefined2)((uint)local_24 >> 0x10);
          uVar5 = FUN_004b934c(CONCAT22(uVar6,(*local_18 - sVar2) + *local_24),CONCAT22(uVar7,0xff),
                               CONCAT22(extraout_var_06,0xffff));
          uVar1 = FUN_004ba190(0xff - (uVar5 & 0xffff));
          *(undefined1 *)param_6 = uVar1;
          uVar6 = (undefined2)((uint)local_1c >> 0x10);
          sVar2 = FUN_004b934c(CONCAT22(uVar6,*local_1c),*local_24,CONCAT22(extraout_var_07,0xffff))
          ;
          uVar5 = FUN_004b934c(CONCAT22(uVar6,(*local_1c - sVar2) + *local_24),CONCAT22(uVar7,0xff),
                               CONCAT22(extraout_var_08,0xffff));
          uVar1 = FUN_004ba190(0xff - (uVar5 & 0xffff));
          *(undefined1 *)((int)param_6 + 1) = uVar1;
          uVar6 = (undefined2)((uint)local_20 >> 0x10);
          sVar2 = FUN_004b934c(CONCAT22(uVar6,*local_20),
                               CONCAT22((short)((uint)((int)param_6 + 1) >> 0x10),*local_24),
                               CONCAT22(extraout_var_09,0xffff));
          uVar5 = FUN_004b934c(CONCAT22(uVar6,(*local_20 - sVar2) + *local_24),CONCAT22(uVar7,0xff),
                               CONCAT22(extraout_var_10,0xffff));
          uVar1 = FUN_004ba190(0xff - (uVar5 & 0xffff));
          *(undefined1 *)(param_6 + 1) = uVar1;
          local_28 = (short *)((int)(param_6 + 1) + uVar3 + 1);
          local_18 = local_18 + iVar8;
          local_1c = local_1c + iVar8;
          local_20 = local_20 + iVar8;
          local_24 = local_24 + iVar8;
        }
        uVar4 = (uint)(byte)((byte)(uVar4 >> 1) | (byte)(uVar4 << 7));
        param_6 = local_28;
      }
    }
    else if (*(char *)(param_1 + 6) == '\x10') {
      for (; param_5 != 0; param_5 = param_5 + -1) {
        if ((param_4 & (byte)uVar4) == 0) {
          local_2c = param_6 + uVar3 + 3;
        }
        else {
          sVar2 = FUN_004b934c(CONCAT22((short)((uint)local_18 >> 0x10),*local_18),*local_24,0xffff)
          ;
          *param_6 = -1 - ((*local_18 - sVar2) + *local_24);
          sVar2 = FUN_004b934c(CONCAT22((short)((uint)local_1c >> 0x10),*local_1c),*local_24,
                               CONCAT22(extraout_var_11,0xffff));
          param_6[1] = -1 - ((*local_1c - sVar2) + *local_24);
          sVar2 = FUN_004b934c(CONCAT22((short)((uint)local_20 >> 0x10),*local_20),
                               CONCAT22((short)((uint)(param_6 + 1) >> 0x10),*local_24),
                               CONCAT22(extraout_var_12,0xffff));
          param_6[2] = -1 - ((*local_20 - sVar2) + *local_24);
          local_2c = param_6 + 2 + uVar3 + 1;
          local_18 = local_18 + iVar8;
          local_1c = local_1c + iVar8;
          local_20 = local_20 + iVar8;
          local_24 = local_24 + iVar8;
        }
        uVar4 = (uint)(byte)((byte)(uVar4 >> 1) | (byte)(uVar4 << 7));
        param_6 = local_2c;
      }
    }
  }
  return;
}

