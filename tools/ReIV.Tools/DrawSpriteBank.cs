namespace ReIV.Tools
{
    /// <summary>Cuerpos originales del banco aislado de CDrawSpriteDC (reversing/CDrawSpriteDC).</summary>
    public static class DrawSpriteBank
    {
        public static readonly DrawListBank.Bank Spec = new DrawListBank.Bank
        {
            Key = "drawsprite", Folder = "reversing/CDrawSpriteDC", SpecFile = "DrawSpriteBank.cs",
            // CBaseDC se enlaza por ReturnFalse; sus otros miembros los compara el banco de CDrawRectDC.
            Classes = new[] { "CBaseDC", "CDrawSpriteDC" }, Headers = new string[0],
            Scope = "Complete original bodies copied and compared with the C++ reconstruction: object bytes, sequence counter, return values and dependency call order and arguments. " +
                "Dependencies (delete, texture bind, untextured begin/end, quad submit) are fixtures. No in-game calls, not a native replacement.",
            Bodies = new[]
            {
                new DrawListBank.Body("CDrawSpriteDC", "Construct", "Construct", 0x7C0F00, 123),
                new DrawListBank.Body("CDrawSpriteDC", "DeletingDestructor", "Destructor", 0x7BF810, 31),
                new DrawListBank.Body("CDrawSpriteDC", "Draw", "Draw", 0x7BF270, 67),
                new DrawListBank.Body("CDrawSpriteDC", "GetSize", "GetSize", 0x4C85D0, 6),
                new DrawListBank.Body("CDrawSpriteDC", "GetSlot5Value", "Slot5", 0x918F90, 6),
                new DrawListBank.Body("CDrawSpriteDC", "ReturnFalse", "ReturnFalse", 0x5FDCD0, 3),
            }
        };
    }
}
