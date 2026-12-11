// rea decompile_all
// name: FUN_004bdf58
// address: 0x4bdf58
// body: available
// range: 0x4bdf58-0x4be785 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004bdf58(int param_1,undefined4 *param_2,int param_3,byte param_4,int param_5,
                 undefined2 *param_6)

{
  bool bVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  uint uVar4;
  undefined4 uVar5;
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
  int local_64;
  int local_60;
  code *local_5c;
  code *local_54;
  code *local_4c;
  code *local_44;
  undefined1 *local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  undefined2 *local_18;
  undefined2 *local_14;
  undefined2 *local_10;
  undefined2 *local_c;
  
  uVar4 = 0x80;
  bVar1 = false;
  if ((*(byte *)(param_1 + 0x140) & 1) == 0) {
    local_60 = 3;
    if ((*(byte *)(param_1 + 0x141) & 1) == 0) {
      local_64 = 3;
    }
    else {
      local_64 = 4;
    }
  }
  else {
    local_60 = 4;
    local_64 = 3;
    if ((*(byte *)(param_1 + 0x141) & 1) != 0) {
      bVar1 = true;
    }
  }
  if (1 < param_3 + 1) {
    local_60 = 1;
  }
  if (*(char *)(param_1 + 5) == '\b') {
    if (param_3 == 0) {
      local_1c = (undefined1 *)*param_2;
      local_20 = local_1c + 1;
      local_24 = local_1c + 2;
      local_28 = local_1c + 3;
    }
    else {
      local_1c = (undefined1 *)*param_2;
      local_20 = (undefined1 *)param_2[1];
      local_24 = (undefined1 *)param_2[2];
      if ((*(byte *)(param_1 + 0x140) & 1) == 0) {
        local_28 = (undefined1 *)0x0;
      }
      else {
        local_28 = (undefined1 *)param_2[3];
      }
    }
    if (*(char *)(param_1 + 6) == '\b') {
      if ((*(byte *)(param_1 + 0x141) & 2) == 0) {
        local_44 = FUN_004ba224;
      }
      else {
        local_44 = FUN_004ba22c;
      }
      if (bVar1) {
        for (; param_5 != 0; param_5 = param_5 + -1) {
          if ((param_4 & (byte)uVar4) != 0) {
            uVar2 = (*local_44)(param_1,*local_1c);
            *(undefined1 *)(param_6 + 1) = uVar2;
            uVar2 = (*local_44)(param_1,*local_20);
            *(undefined1 *)((int)param_6 + 1) = uVar2;
            uVar2 = (*local_44)(param_1,*local_24);
            *(undefined1 *)param_6 = uVar2;
            *(undefined1 *)((int)param_6 + 3) = *local_28;
            local_24 = local_24 + local_60;
            local_20 = local_20 + local_60;
            local_1c = local_1c + local_60;
            local_28 = local_28 + local_60;
          }
          uVar4 = (uint)(byte)((byte)(uVar4 >> 1) | (byte)(uVar4 << 7));
          param_6 = param_6 + 2;
        }
      }
      else {
        for (; param_5 != 0; param_5 = param_5 + -1) {
          if ((param_4 & (byte)uVar4) != 0) {
            uVar2 = (*local_44)(param_1,*local_1c);
            *(undefined1 *)(param_6 + 1) = uVar2;
            uVar2 = (*local_44)(param_1,*local_20);
            *(undefined1 *)((int)param_6 + 1) = uVar2;
            uVar2 = (*local_44)(param_1,*local_24);
            *(undefined1 *)param_6 = uVar2;
            local_24 = local_24 + local_60;
            local_20 = local_20 + local_60;
            local_1c = local_1c + local_60;
          }
          uVar4 = (uint)(byte)((byte)(uVar4 >> 1) | (byte)(uVar4 << 7));
          param_6 = (undefined2 *)((int)param_6 + local_64);
        }
      }
    }
    else if (*(char *)(param_1 + 6) == '\x10') {
      if ((*(byte *)(param_1 + 0x141) & 2) == 0) {
        local_44 = FUN_004ba224;
      }
      else {
        local_44 = FUN_004ba22c;
      }
      if ((*(byte *)(param_1 + 0x140) & 4) == 0) {
        local_5c = (code *)&LAB_004ba228;
      }
      else {
        local_5c = FUN_004ba2a8;
      }
      if (param_3 == 0) {
        local_24 = (undefined1 *)*param_2;
        local_20 = local_24 + 1;
        local_1c = local_24 + 2;
        local_28 = local_24 + 3;
      }
      else {
        local_24 = (undefined1 *)*param_2;
        local_20 = (undefined1 *)param_2[1];
        local_1c = (undefined1 *)param_2[2];
        if ((*(byte *)(param_1 + 0x140) & 1) == 0) {
          local_28 = (undefined1 *)0x0;
        }
        else {
          local_28 = (undefined1 *)param_2[3];
        }
      }
      if (bVar1) {
        for (; param_5 != 0; param_5 = param_5 + -1) {
          if ((param_4 & (byte)uVar4) != 0) {
            uVar2 = (*local_44)(param_1,*local_1c);
            uVar5 = FUN_004b934c(uVar2,CONCAT22(extraout_var_06,0xffff),CONCAT22(extraout_var,0xff))
            ;
            uVar3 = (*local_5c)(param_1,uVar5);
            param_6[2] = uVar3;
            uVar2 = (*local_44)(param_1,*local_20);
            uVar5 = FUN_004b934c(uVar2,CONCAT22(extraout_var_07,0xffff),
                                 CONCAT22(extraout_var_00,0xff));
            uVar3 = (*local_5c)(param_1,uVar5);
            param_6[1] = uVar3;
            uVar2 = (*local_44)(param_1,*local_24);
            uVar5 = FUN_004b934c(uVar2,CONCAT22(extraout_var_08,0xffff),
                                 CONCAT22(extraout_var_01,0xff));
            uVar3 = (*local_5c)(param_1,uVar5);
            *param_6 = uVar3;
            uVar5 = FUN_004b934c(*local_28,0xffff,CONCAT22(extraout_var_02,0xff));
            uVar3 = (*local_5c)(param_1,uVar5);
            param_6[3] = uVar3;
            local_24 = local_24 + local_60;
            local_20 = local_20 + local_60;
            local_1c = local_1c + local_60;
            local_28 = local_28 + local_60;
          }
          uVar4 = (uint)(byte)((byte)(uVar4 >> 1) | (byte)(uVar4 << 7));
          param_6 = param_6 + 4;
        }
      }
      else {
        for (; param_5 != 0; param_5 = param_5 + -1) {
          if ((param_4 & (byte)uVar4) != 0) {
            uVar2 = (*local_44)(param_1,*local_1c);
            uVar5 = FUN_004b934c(uVar2,CONCAT22(extraout_var_09,0xffff),
                                 CONCAT22(extraout_var_03,0xff));
            uVar3 = (*local_5c)(param_1,uVar5);
            param_6[2] = uVar3;
            uVar2 = (*local_44)(param_1,*local_20);
            uVar5 = FUN_004b934c(uVar2,CONCAT22(extraout_var_10,0xffff),
                                 CONCAT22(extraout_var_04,0xff));
            uVar3 = (*local_5c)(param_1,uVar5);
            param_6[1] = uVar3;
            uVar2 = (*local_44)(param_1,*local_24);
            uVar5 = FUN_004b934c(uVar2,CONCAT22(extraout_var_11,0xffff),
                                 CONCAT22(extraout_var_05,0xff));
            uVar3 = (*local_5c)(param_1,uVar5);
            *param_6 = uVar3;
            local_24 = local_24 + local_60;
            local_20 = local_20 + local_60;
            local_1c = local_1c + local_60;
          }
          uVar4 = (uint)(byte)((byte)(uVar4 >> 1) | (byte)(uVar4 << 7));
          param_6 = param_6 + local_64;
        }
      }
    }
  }
  else if (*(char *)(param_1 + 5) == '\x10') {
    if (param_3 == 0) {
      local_c = (undefined2 *)*param_2;
      local_10 = local_c + 1;
      local_14 = local_c + 2;
      local_18 = local_c + 3;
    }
    else {
      local_c = (undefined2 *)*param_2;
      local_10 = (undefined2 *)param_2[1];
      local_14 = (undefined2 *)param_2[2];
      if ((*(byte *)(param_1 + 0x140) & 1) == 0) {
        local_18 = (undefined2 *)0x0;
      }
      else {
        local_18 = (undefined2 *)param_2[3];
      }
    }
    if (*(char *)(param_1 + 6) == '\b') {
      if ((*(byte *)(param_1 + 0x141) & 2) == 0) {
        if ((*(byte *)(param_1 + 0x140) & 4) == 0) {
          local_4c = FUN_004ba238;
        }
        else {
          local_4c = FUN_004ba290;
        }
      }
      else if ((*(byte *)(param_1 + 0x140) & 4) == 0) {
        local_4c = FUN_004ba24c;
      }
      else {
        local_4c = FUN_004ba26c;
      }
      if ((*(byte *)(param_1 + 0x140) & 4) == 0) {
        local_54 = FUN_004ba238;
      }
      else {
        local_54 = FUN_004ba290;
      }
      if (bVar1) {
        for (; param_5 != 0; param_5 = param_5 + -1) {
          if ((param_4 & (byte)uVar4) != 0) {
            uVar2 = (*local_4c)(param_1,*local_c);
            *(undefined1 *)(param_6 + 1) = uVar2;
            uVar2 = (*local_4c)(param_1,*local_10);
            *(undefined1 *)((int)param_6 + 1) = uVar2;
            uVar2 = (*local_4c)(param_1,*local_14);
            *(undefined1 *)param_6 = uVar2;
            uVar2 = (*local_54)(param_1,*local_18);
            *(undefined1 *)((int)param_6 + 3) = uVar2;
            local_14 = local_14 + local_60;
            local_10 = local_10 + local_60;
            local_c = local_c + local_60;
            local_18 = local_18 + local_60;
          }
          uVar4 = (uint)(byte)((byte)(uVar4 >> 1) | (byte)(uVar4 << 7));
          param_6 = param_6 + 2;
        }
      }
      else {
        for (; param_5 != 0; param_5 = param_5 + -1) {
          if ((param_4 & (byte)uVar4) != 0) {
            uVar2 = (*local_4c)(param_1,*local_c);
            *(undefined1 *)(param_6 + 1) = uVar2;
            uVar2 = (*local_4c)(param_1,*local_10);
            *(undefined1 *)((int)param_6 + 1) = uVar2;
            uVar2 = (*local_4c)(param_1,*local_14);
            *(undefined1 *)param_6 = uVar2;
            local_14 = local_14 + local_60;
            local_10 = local_10 + local_60;
            local_c = local_c + local_60;
          }
          uVar4 = (uint)(byte)((byte)(uVar4 >> 1) | (byte)(uVar4 << 7));
          param_6 = (undefined2 *)((int)param_6 + local_64);
        }
      }
    }
    else if (*(char *)(param_1 + 6) == '\x10') {
      if ((*(byte *)(param_1 + 0x140) & 4) == 0) {
        local_5c = (code *)&LAB_004ba228;
      }
      else {
        local_5c = FUN_004ba2a8;
      }
      if (param_3 == 0) {
        local_14 = (undefined2 *)*param_2;
        local_10 = local_14 + 1;
        local_c = local_14 + 2;
        local_18 = local_14 + 3;
      }
      else {
        local_14 = (undefined2 *)*param_2;
        local_10 = (undefined2 *)param_2[1];
        local_c = (undefined2 *)param_2[2];
        if ((*(byte *)(param_1 + 0x140) & 1) == 0) {
          local_18 = (undefined2 *)0x0;
        }
        else {
          local_18 = (undefined2 *)param_2[3];
        }
      }
      if (bVar1) {
        for (; param_5 != 0; param_5 = param_5 + -1) {
          if ((param_4 & (byte)uVar4) != 0) {
            uVar3 = (*local_5c)(param_1,*local_c);
            param_6[2] = uVar3;
            uVar3 = (*local_5c)(param_1,*local_10);
            param_6[1] = uVar3;
            uVar3 = (*local_5c)(param_1,*local_14);
            *param_6 = uVar3;
            uVar3 = (*local_5c)(param_1,*local_18);
            param_6[3] = uVar3;
            local_14 = local_14 + local_60;
            local_10 = local_10 + local_60;
            local_c = local_c + local_60;
            local_18 = local_18 + local_60;
          }
          uVar4 = (uint)(byte)((byte)(uVar4 >> 1) | (byte)(uVar4 << 7));
          param_6 = param_6 + 4;
        }
      }
      else {
        for (; param_5 != 0; param_5 = param_5 + -1) {
          if ((param_4 & (byte)uVar4) != 0) {
            uVar3 = (*local_5c)(param_1,*local_c);
            param_6[2] = uVar3;
            uVar3 = (*local_5c)(param_1,*local_10);
            param_6[1] = uVar3;
            uVar3 = (*local_5c)(param_1,*local_14);
            *param_6 = uVar3;
            local_14 = local_14 + local_60;
            local_10 = local_10 + local_60;
            local_c = local_c + local_60;
          }
          uVar4 = (uint)(byte)((byte)(uVar4 >> 1) | (byte)(uVar4 << 7));
          param_6 = param_6 + local_64;
        }
      }
    }
  }
  return;
}

