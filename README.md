# preluder
Why not prioritize minimalism of primitive features without compilation and runtime overhead?

## Fast to plug-in use
You can include prelude.hpp for common and lightweight functionality and other headers for extended utilization.

Namespaces that are included when preluder/prelude.hpp gets included
- types  -- modern native type aliases without any standart library includes
- typeutils  -- type utility and traits such as is_same<T, U>, is_class<T> and is_lvref<T>
- concepts  -- concepts such as IntConcept, CharConcept and NumericConcept

Namespaces that are not included via preluder/prelude.hpp
- bit-types  -- essentially defined via _BitInt() feature
- utils  -- generic utilities such as move and forward
- mem  -- memory related functionality(copyBytes, copyN, construct, destruct) and preluder's allocator system


# License
This project is under [MIT](LICENSE.txt) license.
