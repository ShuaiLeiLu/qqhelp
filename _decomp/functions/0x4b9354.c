// rea decompile_all
// name: FUN_004b9354
// address: 0x4b9354
// body: available
// range: 0x4b9354-0x4b9497 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004b9354(int param_1,int param_2)

{
  char cVar1;
  undefined2 uVar2;
  undefined2 *puVar3;
  undefined2 uVar4;
  uint uVar5;
  undefined4 uVar6;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined1 local_10;
  undefined1 local_f;
  
  FUN_004b9a94(param_1);
  cVar1 = *(char *)(param_2 + 9);
  if (cVar1 == '\0') {
LAB_004b937d:
    if (*(char *)(param_2 + 8) == '\x02') {
      uVar4 = **(undefined2 **)(param_1 + 0x70);
      uVar5 = FUN_004b934c(CONCAT22((short)((uint)*(undefined2 **)(param_1 + 0x70) >> 0x10),
                                    CONCAT11((char)uVar4,(char)((ushort)uVar4 >> 8))),0xf,3);
      *(uint *)(param_1 + 0x94) = uVar5 & 0xffff;
    }
    else if (*(char *)(param_2 + 8) == '\x10') {
      uVar4 = **(undefined2 **)(param_1 + 0x70);
      uVar5 = FUN_004b934c(CONCAT22((short)((uint)*(undefined2 **)(param_1 + 0x70) >> 0x10),
                                    CONCAT11((char)uVar4,(char)((ushort)uVar4 >> 8))),0xff,0xffff);
      *(uint *)(param_1 + 0x94) = uVar5 & 0xffff;
    }
    else {
      *(uint *)(param_1 + 0x94) = (uint)(byte)((ushort)**(undefined2 **)(param_1 + 0x70) >> 8);
    }
  }
  else {
    if (cVar1 != '\x02') {
      if (cVar1 == '\x04') goto LAB_004b937d;
      if (cVar1 != '\x06') {
        *(uint *)(param_1 + 0x94) = (uint)**(byte **)(param_1 + 0x70);
        return;
      }
    }
    puVar3 = *(undefined2 **)(param_1 + 0x70);
    if (*(char *)(param_2 + 8) == '\x10') {
      uVar4 = FUN_004b934c(CONCAT22((short)((uint)puVar3 >> 0x10),
                                    CONCAT11((char)*puVar3,(char)((ushort)*puVar3 >> 8))),0xff,
                           0xffff);
      uVar2 = puVar3[1];
      local_10 = FUN_004b934c(CONCAT22((short)((uint)(puVar3 + 1) >> 0x10),
                                       CONCAT11((char)uVar2,(char)((ushort)uVar2 >> 8))),
                              CONCAT22(extraout_var_01,0xff),CONCAT22(extraout_var,0xffff));
      uVar2 = puVar3[2];
      local_f = FUN_004b934c(CONCAT22((short)((uint)(puVar3 + 2) >> 0x10),
                                      CONCAT11((char)uVar2,(char)((ushort)uVar2 >> 8))),
                             CONCAT22(extraout_var_02,0xff),CONCAT22(extraout_var_00,0xffff));
    }
    else {
      uVar4 = CONCAT11((char)*puVar3,(char)((ushort)*puVar3 >> 8));
      local_10 = (undefined1)((ushort)puVar3[1] >> 8);
      local_f = (undefined1)((ushort)puVar3[2] >> 8);
    }
    uVar6 = FUN_00408b74(uVar4,local_10,local_f);
    *(undefined4 *)(param_1 + 0x94) = uVar6;
  }
  return;
}

